#include <WiFi.h>

String reseauCible = "Freebox-6A7704";

void setup() {

  Serial.begin(115200);

  delay(2000);

  WiFi.mode(WIFI_STA); //mode station Wi-Fi

  Serial.println("NOCTURNE-ESP v0.3");
  Serial.println("WiFi Recon Scanner");

}

void loop() {

  Serial.println("");
  Serial.println("Recherche de reseaux WiFi...");

  int n = WiFi.scanNetworks(false, false, true); //recherche les points d'accès visibles
  int compteur = 0; //compte combien de fois le SSID apparaît

  Serial.print("Reseaux detectes : ");
  Serial.println(n);

  if (n > 0) {
    for (int i = 0; i < n; i++) {

      Serial.println("-----------------");

      Serial.print("SSID : ");
      Serial.println(WiFi.SSID(i));

      Serial.print("Canal : ");
      Serial.println(WiFi.channel(i));

      Serial.print("Signal : ");
      Serial.print(WiFi.RSSI(i)); //récupère la puissance du signal Wi-Fi
      Serial.println(" dBm");

      Serial.print("BSSID : "); //récupère le BSSID de chaque point d'accès
      Serial.println(WiFi.BSSIDstr(i));

      Serial.print("Securite : ");

      switch (WiFi.encryptionType(i)) { //permet d'exécuter différentes instruction selon la valeur d'une variable

        case WIFI_AUTH_OPEN:
          Serial.println("OUVERT");
          break;

        case WIFI_AUTH_WEP:
          Serial.println("WEP");
          break;

        case WIFI_AUTH_WPA_PSK:
          Serial.println("WPA");
          break;

        case WIFI_AUTH_WPA2_PSK:
          Serial.println("WPA2");
          break;

        case WIFI_AUTH_WPA_WPA2_PSK:
          Serial.println("WPA/WPA2");
          break;

        case WIFI_AUTH_WPA3_PSK:
          Serial.println("WPA3");
          break;

        case WIFI_AUTH_WPA2_WPA3_PSK:
          Serial.println("WPA2/WPA3");
          break;

        default:
          Serial.println("AUTRE / INCONNU");
          break;

      }

      if (WiFi.SSID(i) == reseauCible) {

        compteur++;

      }

    }

    Serial.println("-------------------");

    Serial.print("Points d'acces trouves pour ");
    Serial.print(reseauCible);
    Serial.print(" : ");
    Serial.println(compteur);

  }

  WiFi.scanDelete();

  delay(10000);

}