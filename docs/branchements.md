# Branchements

## Remarque

Les schémas détaillés sont disponibles dans le dossier `schematics/`.

## 1. MFRC522

Connexion du module RFID au microcontrôleur ESP32-S3 via l’interface SPI.

Fonctions principales :
- lecture de cartes RFID de test
- récupération des UID
- validation de la communication SPI

## 2. CC1101

Connexion du module CC1101 à l’ESP32-S3 pour les tests radiofréquences.

Fonctions principales :
- lecture de la version du module
- mesure RSSI
- surveillance radio sur 433 MHz

## 3. Infrarouge

Connexion d’un récepteur infrarouge et d’une LED infrarouge.

Fonctions principales :
- réception de codes IR
- décodage du protocole NEC / NEC2
- émission IR en cours d’intégration / de test

## 4. Boutons

Utilisés pour la navigation dans les menus et le contrôle des fonctions.
