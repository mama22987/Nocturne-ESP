#define NO_LED_RECEIVE_FEEDBACK_CODE
#define IR_SEND_PIN 16
#define NO_LED_SEND_FEEDBACK_CODE
#include <IRremote.hpp>
#include <SPI.h>
#include <MFRC522.h>
#include <string.h>
#include <driver/gpio.h>
#include <Preferences.h>
Preferences reglages;
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

Adafruit_SSD1306 ecran(128, 64, &Wire, -1);
bool ecranPret = false;

const byte uidBleu[] = { 0xE7, 0x49, 0xC4, 0x2E };
const byte uidBlanc[] = { 0x26, 0xA8, 0x30, 0x8E };

#define SS_PIN 4
#define RST_PIN 5

MFRC522 rfid(SS_PIN, RST_PIN);  // Instance of the class

// Init array that will store new NUID
byte nuidPICC[4];

enum Mode { ACCUEIL,
            BADGES,
            INFRAROUGE,
            RADIO };
Mode modeActuel = ACCUEIL;
float seuilHaut = -62.0f;

bool nouveauClic() {
  static int derniereLecture = HIGH;
  static int etatConfirme = HIGH;
  static unsigned long dernierChangement = 0;

  int lecture = digitalRead(0);
  unsigned long maintenant = millis();

  if (lecture != derniereLecture) {
    derniereLecture = lecture;
    dernierChangement = maintenant;
  }

  if (lecture != etatConfirme && maintenant - dernierChangement >= 30) {
    etatConfirme = lecture;
    return etatConfirme == LOW;
  }

  return false;
}

unsigned long dureeAppuiPlus() {
  static int derniereLecture = HIGH;
  static int etatConfirme = HIGH;
  static unsigned long dernierChangement = 0;
  static unsigned long debutAppui = 0;

  int lecture = digitalRead(17);
  unsigned long maintenant = millis();

  if (lecture != derniereLecture) {
    derniereLecture = lecture;
    dernierChangement = maintenant;
  }

  if (lecture != etatConfirme && maintenant - dernierChangement >= 30) {
    etatConfirme = lecture;
    if (etatConfirme == LOW) {
      debutAppui = maintenant;
    } else {
      return maintenant - debutAppui;
    }
  }

  return 0;
}

bool nouveauClicMoins() {
  static int derniereLecture = HIGH;
  static int etatConfirme = HIGH;
  static unsigned long dernierChangement = 0;

  int lecture = digitalRead(18);
  unsigned long maintenant = millis();

  if (lecture != derniereLecture) {
    derniereLecture = lecture;
    dernierChangement = maintenant;
  }

  if (lecture != etatConfirme && maintenant - dernierChangement >= 30) {
    etatConfirme = lecture;
    return etatConfirme == LOW;
  }

  return false;
}

byte dernierStatutCC1101 = 0;

int registreRadio(byte commande, byte valeur) {
  const int csRadio = 7;
  digitalWrite(4, HIGH);  // Laisse le lecteur de badges de côté
  SPI.beginTransaction(SPISettings(1000000, MSBFIRST, SPI_MODE0));
  digitalWrite(csRadio, LOW);  // Sélectionne la radio

  unsigned long debut = millis();
  while (gpio_get_level(GPIO_NUM_13) == HIGH) {
    if (millis() - debut >= 10) {
      digitalWrite(csRadio, HIGH);
      SPI.endTransaction();
      Serial.println("CC1101 indisponible (SO reste haut)");
      return -1;
    }
  }

  dernierStatutCC1101 = SPI.transfer(commande);
  int reponse = SPI.transfer(valeur);
  digitalWrite(csRadio, HIGH);
  SPI.endTransaction();
  return reponse;
}

void afficherVersionCC1101() {
  int version = registreRadio(0xF1, 0x00);
  if (version < 0) return;

  byte etat = (dernierStatutCC1101 >> 4) & 0x07;

  Serial.print("Version CC1101 = 0x");
  Serial.println(version, HEX);
  Serial.print("Etat radio = ");
  Serial.println(etat);

  if (etat == 0) {
    Serial.println("Radio on standby");
  }
}

void mesurerRadio433(bool surDemande) {
  static unsigned long derniereMesure = 0;
  unsigned long maintenant = millis();

  if (!surDemande && maintenant - derniereMesure < 500UL) {
    return;
  }
  derniereMesure = maintenant;

  const byte sansAction = 0x3D;

  if (registreRadio(0x33, sansAction) < 0) return;  // Calibre la radio
  delayMicroseconds(1500);

  if (registreRadio(0x34, sansAction) < 0) return;
  delayMicroseconds(1000);
  if (surDemande) afficherVersionCC1101();

  delay(5);  // Laisse la mesure se stabiliser
  int rssiBrut = registreRadio(0xF4, 0x00);
  byte etatAuReleve = (dernierStatutCC1101 >> 4) & 0x07;

  if (rssiBrut >= 0 && etatAuReleve == 1) {
    if (rssiBrut >= 128) {
      rssiBrut -= 256;
    }

    float rssiDbm = rssiBrut / 2.0f - 74.0f;
    static float picDbm = rssiDbm;

    if (modeActuel == RADIO && ecranPret) {
      ecran.fillRect(0, 40, 128, 24, SSD1306_BLACK);
      ecran.setTextSize(1);
      ecran.setTextColor(SSD1306_WHITE);
      ecran.setCursor(0, 40);
      ecran.print("RSSI ");
      ecran.print(rssiDbm, 1);
      ecran.print(" dBm");
      ecran.setCursor(0, 52);
      ecran.print("Seuil Haut ");
      ecran.print(seuilHaut, 1);
      ecran.print(" dBm");
      ecran.display();
    }

    if (rssiDbm >= picDbm) {
      picDbm = rssiDbm;
    }

    Serial.print("RSSI = ");
    Serial.print(rssiDbm, 1);
    Serial.print(" dBm | Pic = ");
    Serial.print(picDbm, 1);
    Serial.println(" dBm");

    const float seuilBas = seuilHaut - 1.0f;
    static bool alerteActive = false;
    
    if (!alerteActive && rssiDbm >= seuilHaut) {
      alerteActive = true;
      Serial.println("Niveau radio haut");
    } else if (alerteActive && rssiDbm <= seuilBas) {
      alerteActive = false;
      Serial.println("Niveau redescendu");
    }
  } else {
    Serial.println("RSSI indisponible");
  }

  if (registreRadio(0x36, sansAction) < 0) return;  // Retour au repos
  delayMicroseconds(1000);
  if (surDemande) afficherVersionCC1101();
}

void reglerFrequence433() {
  if (registreRadio(0x0D, 0x10) < 0) return;  // Écrit FREQ2

  int freq2 = registreRadio(0x8D, 0x00);      // Relit FREQ2
  if (freq2 < 0) return;
  Serial.println(freq2, HEX);

  if (registreRadio(0x0E, 0xB0) < 0) return;  // Écrit FREQ2

  int freq1 = registreRadio(0x8E, 0x00);      // Relit FREQ2
  if (freq1 < 0) return;
  Serial.println(freq1, HEX);

  if (registreRadio(0x0F, 0x71) < 0) return;  // Écrit FREQ2

  int freq0 = registreRadio(0x8F, 0x00);      // Relit FREQ2
  if (freq0 < 0) return;
  Serial.println(freq0, HEX);

  mesurerRadio433(true);
}

void sauvegarderSeuil() {
  if (reglages.putFloat("seuilHaut", seuilHaut) > 0) {
    Serial.println("Seuil sauvegarde");
  } else {
    Serial.println("Echec de la sauvegarde");
  }
}

void actualiserEcran() {
  static int dernierModeAffiche = -1;

  if (!ecranPret || modeActuel == dernierModeAffiche) {
    return;
  }

  ecran.clearDisplay();  // Efface l’image en mémoire
  ecran.setTextColor(SSD1306_WHITE);

  ecran.setTextSize(2);
  ecran.setCursor(0, 0);
  if (modeActuel == ACCUEIL) {
    ecran.print("ACCUEIL");
  } else if (modeActuel == BADGES) {
    ecran.print("BADGES");
  } else if (modeActuel == INFRAROUGE) {
    ecran.print("INFRAROUGE");
  } else if (modeActuel == RADIO) {
    ecran.print("RADIO");
  }

  ecran.setTextSize(1);
  ecran.setCursor(0, 24);
  ecran.print("BOOT = menu");

  ecran.display();  // Envoie l’image préparée à l’écran

  dernierModeAffiche = modeActuel;
}

void setup() {
  pinMode(0, INPUT_PULLUP);
  pinMode(17, INPUT_PULLUP);
  pinMode(18, INPUT_PULLUP);
  IrReceiver.begin(6);
  Serial.begin(9600);
  if (reglages.begin("monflipper")) {
    seuilHaut = reglages.getFloat("seuilHaut", seuilHaut);
  } else {
    Serial.println("Memoire indisponible");
  }

  Serial.print("Seuil au demarrage = ");
  Serial.print(seuilHaut, 1);
  Serial.println(" dBm");
  pinMode(7, OUTPUT);
  digitalWrite(7, HIGH);
  SPI.begin();      // Init SPI bus
  rfid.PCD_Init();  // Init MFRC522

  Serial.println("Home | 1 - Badge | 2 - Infrared | v - Radio");
  if (Wire.begin(8, 9, 100000) &&
      ecran.begin(SSD1306_SWITCHCAPVCC, 0x3C, false, false)) {
    ecranPret = true;
  } else {
    Serial.println("Initialisation OLED impossible");
  }
}

void loop() {

  actualiserEcran();

  if (nouveauClic()) {
    if (modeActuel == ACCUEIL) {
      modeActuel = BADGES;
      Serial.println("Mode badge");
    } else if (modeActuel == BADGES) {
      modeActuel = INFRAROUGE;
      Serial.println("Mode infrared");
    } else if (modeActuel == INFRAROUGE){
      modeActuel = RADIO;
      Serial.println("Mode Radio");
      afficherVersionCC1101();
      reglerFrequence433();
    } else {
      modeActuel = ACCUEIL;
      Serial.println("Home");
    }
  }

  unsigned long duree = dureeAppuiPlus();

  if (modeActuel == INFRAROUGE && duree > 0) {
    IrSender.sendNEC(0x5583, 0x99, 0);
    Serial.println("Touche 0x99 envoyee");
  }

  if (modeActuel == RADIO && duree > 0) {

    if (duree >= 1000UL) {
      sauvegarderSeuil();
    } else {
      seuilHaut += 1.0f;
      Serial.print("Seuil haut = ");
      Serial.print(seuilHaut, 1);
      Serial.println(" dBm");
    }
  }

  if (nouveauClicMoins() && modeActuel == RADIO) {
    seuilHaut -= 1.0f;
    Serial.print("Seuil haut = ");
    Serial.print(seuilHaut, 1);
    Serial.println(" dBm");
  }

  while (Serial.available() > 0) {
    char touche = Serial.read();

    if (touche == '1') {
      modeActuel = BADGES;
      Serial.println("Mode badge | Scan badge | 0 - Return");
    } else if (touche == '0') {
      modeActuel = ACCUEIL;
      Serial.println("Home | 1 - Badge | 2 - Infrared | v - Radio");
    } else if (touche == '2') {
      modeActuel = INFRAROUGE;
      Serial.println("Mode infrared | Scan infrared | 0 - Return");
    } else if (touche == 'v') {
      modeActuel = RADIO;
      Serial.println("Mode Radio | Scan Radio | 0 - Return");
      afficherVersionCC1101();
      reglerFrequence433();
    } else if (modeActuel == RADIO && (touche == '+' || touche == '-')) {
      if (touche == '+') {
        seuilHaut += 1.0f;
      } else {
        seuilHaut -= 1.0f;
      }

      Serial.print("Seuil haut = ");
      Serial.print(seuilHaut, 1);
      Serial.println(" dBm");
    } else if (modeActuel == RADIO && touche == 's') {
      sauvegarderSeuil();
    }
  }

  if (IrReceiver.decode()) {
    bool repetition = (IrReceiver.decodedIRData.flags & IRDATA_FLAGS_IS_REPEAT) != 0;

    if (modeActuel == INFRAROUGE && !repetition) {

      if (IrReceiver.decodedIRData.command == 0x98) {
        Serial.println(F("Volume +"));
        // do something
      } else if (IrReceiver.decodedIRData.command == 0x99) {
        Serial.println(F("Volume -"));
        // do something else
      }
    }

    IrReceiver.resume();
  }

  if (modeActuel == RADIO) {
    mesurerRadio433(false);
  }

  if (modeActuel != BADGES) {
    return;
  }

  // Reset the loop if no new card present on the sensor/reader. This saves the entire process when idle.
  if (!rfid.PICC_IsNewCardPresent())
    return;

  // Verify if the NUID has been readed
  if (!rfid.PICC_ReadCardSerial())
    return;

  if (rfid.uid.size == sizeof(uidBleu) && memcmp(rfid.uid.uidByte, uidBleu, sizeof(uidBleu)) == 0) {
    Serial.println("Porte-cles bleu");
  } else if (rfid.uid.size == sizeof(uidBlanc) && memcmp(rfid.uid.uidByte, uidBlanc, sizeof(uidBlanc)) == 0) {
    Serial.println("Carte blanche");
  }

  Serial.print(F("PICC type: "));
  MFRC522::PICC_Type piccType = rfid.PICC_GetType(rfid.uid.sak);
  Serial.println(rfid.PICC_GetTypeName(piccType));

  // Check is the PICC of Classic MIFARE type
  if (piccType != MFRC522::PICC_TYPE_MIFARE_MINI && piccType != MFRC522::PICC_TYPE_MIFARE_1K && piccType != MFRC522::PICC_TYPE_MIFARE_4K) {
    Serial.println(F("Your tag is not of type MIFARE Classic."));
    return;
  }

  if (rfid.uid.uidByte[0] != nuidPICC[0] || rfid.uid.uidByte[1] != nuidPICC[1] || rfid.uid.uidByte[2] != nuidPICC[2] || rfid.uid.uidByte[3] != nuidPICC[3]) {
    Serial.println(F("A new card has been detected."));

    // Store NUID into nuidPICC array
    for (byte i = 0; i < 4; i++) {
      nuidPICC[i] = rfid.uid.uidByte[i];
    }

    Serial.println(F("The NUID tag is:"));
    Serial.print(F("In hex: "));
    printHex(rfid.uid.uidByte, rfid.uid.size);
    Serial.println();
    Serial.print(F("In dec: "));
    printDec(rfid.uid.uidByte, rfid.uid.size);
    Serial.println();
  } else Serial.println(F("Card read previously."));

  // Halt PICC
  rfid.PICC_HaltA();

  // Stop encryption on PCD
  rfid.PCD_StopCrypto1();
}


  /**
 * Helper routine to dump a byte array as hex values to Serial. 
 */
  void printHex(byte * buffer, byte bufferSize) {
    for (byte i = 0; i < bufferSize; i++) {
      Serial.print(buffer[i] < 0x10 ? " 0" : " ");
      Serial.print(buffer[i], HEX);
    }
  }

  /**
 * Helper routine to dump a byte array as dec values to Serial.
 */
  void printDec(byte * buffer, byte bufferSize) {
    for (byte i = 0; i < bufferSize; i++) {
      Serial.print(' ');
      Serial.print(buffer[i], DEC);
    }
  }
