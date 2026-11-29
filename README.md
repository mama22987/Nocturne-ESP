# NOCTURNE ESP

### DIY Flipper Zero | ESP32-S3

![Platform](https://img.shields.io/badge/Platform-ESP32--S3-blue)
![Language](https://img.shields.io/badge/Language-C%2B%2B-orange)
![Status](https://img.shields.io/badge/Status-In%20Development-yellow)
![Project](https://img.shields.io/badge/Project-Personal-purple)

## Présentation

Nocturne ESP est un projet personnel de conception
d'un outil portable d'expérimentation électronique
et de cybersécurité, inspiré du Flipper Zero.

Basé sur un microcontrôleur ESP32-S3, ce projet
vise à réunir plusieurs technologies au sein
d'un appareil modulaire.

Il s'inscrit dans ma démarche d'apprentissage
autodidacte de l'informatique, des systèmes
embarqués et de la cybersécurité.

## Objectifs

- Comprendre les protocoles de communication.
- Développer un firmware personnalisé.
- Intégrer différents modules électroniques.
- Approfondir mes compétences en programmation.
- Concevoir un appareil autonome et évolutif.

## Matériel utilisé

| Composant | Utilisation |
|---|---|
| ESP32-S3 N16R8 | Microcontrôleur principal |
| CC1101 | Communication radiofréquence |
| MFRC522 | Lecture RFID 13,56 MHz |
| Récepteur infrarouge | Réception de signaux IR |
| LED infrarouge | Émission de signaux IR |
| Boutons | Navigation et contrôle |
| Breadboard | Prototypage |
| Écran | Interface utilisateur prévue |

## Fonctionnalités

### Opérationnelles

- [x] Communication SPI
- [x] Lecture de cartes RFID de test
- [x] Réception de signaux infrarouges
- [x] Détection du protocole NEC
- [x] Mesure de puissance radio RSSI
- [x] Surveillance radio à 433 MHz
- [x] Alertes selon les seuils RSSI
- [x] Navigation entre les différents modes

### En développement

- [ ] Validation complète de l'émission infrarouge
- [ ] Communication radio entre modules de test
- [ ] Interface graphique sur écran
- [ ] Système de sauvegarde des données
- [ ] Intégration dans un boîtier imprimé en 3D
- [ ] Alimentation portable autonome

## Compétences développées

- Programmation C/C++
- Arduino IDE
- Systèmes embarqués
- Communication SPI
- Gestion des GPIO
- Protocoles RFID et infrarouges
- Analyse radiofréquence
- Débogage matériel et logiciel
- Prototypage électronique

## Documentation technique

- [Documentation générale](docs/documentation-technique.md)
- [Liste du matériel](docs/materiel.md)
- [Branchements électroniques](docs/branchements.md)
- [Tests réalisés](docs/tests.md)

## Schémas électroniques

### Architecture générale

![Architecture générale](schematics/schema_general.svg)

### Schémas détaillés

- [Module radio CC1101](schematics/schema_esp32_cc1101.svg)
- [Module RFID MFRC522](schematics/schema_esp32_rc522.svg)
- [Récepteur infrarouge](schematics/schema_esp32_ir.svg)
- [Émetteur infrarouge](schematics/schema_esp32_ir_receveur.svg)
- [Bouton externe](schematics/boutton_externe.svg)
- [écran OLED](schematics/schéma_OLED_SSD1306.svg)

## Code source

- [Firmware Arduino C/C++](firmwares/MonFlipper.ino)


## Aperçu du prototype

### Montage électronique
![Prototype](images/prototype.jpg)

### Modules et branchements
![Modules](images/Modules.jpg)

### Tests de fonctionnement
![Tests](images/Test.jpg)
![Tests2](images/Test1.jpg)
![Tests3](images/Test2.jpg)


## Cadre d'utilisation

Ce projet est destiné à l'apprentissage,
à l'expérimentation et à la cybersécurité éthique.

Les expérimentations sont réalisées sur du
matériel personnel ou explicitement autorisé.

## Évolution du projet

Projet personnel en cours de développement
depuis novembre 2026.

La documentation et le firmware seront enrichis
au fur et à mesure de son évolution.
