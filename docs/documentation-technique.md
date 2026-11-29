# Documentation technique — Nocturne ESP

## 1. Présentation du projet

Nocturne ESP est un projet personnel de conception d’un outil
d’expérimentation électronique inspiré du Flipper Zero.

Le projet repose sur un microcontrôleur ESP32-S3 et vise à intégrer
plusieurs fonctionnalités liées à l’électronique embarquée :
lecture RFID, réception et émission infrarouge, ainsi que
analyse radiofréquence via un module CC1101.

## 2. Objectifs techniques

- Développer un firmware modulaire en C/C++
- Mettre en œuvre différents protocoles de communication
- Intégrer plusieurs modules matériels à un même système
- Documenter les branchements et les tests réalisés
- Approfondir les compétences en systèmes embarqués

## 3. Architecture générale

Le système est construit autour de l’ESP32-S3 qui pilote les différents
modules via les interfaces SPI, GPIO et autres entrées/sorties.

Modules principaux utilisés :
- ESP32-S3 N16R8
- CC1101
- MFRC522
- Récepteur infrarouge
- LED infrarouge
- Boutons de navigation
- Écran (prévu / en cours d’intégration)

## 4. Fonctionnalités actuellement disponibles

- Lecture RFID de cartes de test
- Réception infrarouge
- Détection du protocole NEC / NEC2
- Mesure RSSI avec le CC1101
- Scan radio 433 MHz
- Navigation entre plusieurs modes

## 5. Compétences mises en œuvre

- Programmation C/C++
- Développement sur ESP32
- Utilisation d’Arduino IDE
- Communication SPI
- Gestion des GPIO
- Intégration de modules électroniques
- Débogage matériel et logiciel
- Organisation d’un projet technique

## 6. État du projet

Projet en cours de développement.

Les futures évolutions prévues sont :
- amélioration de l’interface utilisateur
- intégration complète de l’écran
- amélioration de l’émission infrarouge
- ajout de nouvelles fonctions radio
- intégration dans un boîtier final
