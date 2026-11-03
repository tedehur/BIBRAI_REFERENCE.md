# 📡 BIBRAI Hertzien - Communication Satellite & Survie

Ce projet est conçu pour les communications radio (LoRa, BLE) sur des microcontrôleurs (ESP32 / LilyGO). Il répond aux contraintes des réseaux extrêmes où le signal est instable, bruité ou coupé.

## 🎯 Le Concept : Structure Spatiale
Contrairement au projet Hôpital (écriture directe), ce projet n'envoie pas de texte. Il envoie des codes ultra-courts (1 octet) qui correspondent à une table d'urgence gravée dans le récepteur (ex: `0x0F` = Tsunami).

Pour éviter qu'un bit perdu ne transforme une alerte en une autre, les codes sont **espacés en binaire** (Distance de Hamming). Le récepteur peut ainsi détecter et corriger les erreurs légères.

## 🛡️ La Règle d'Or
Si le signal est trop bruité et que l'erreur est trop grande, le système refuse de deviner. Il affiche "ERREUR : Signal trop bruité". C'est le principe du **"Refuser plutôt que mentir"**.

## 📂 Contenu du dépôt
*   `bibrai.cpp` : Le code C++ optimisé pour l'ESP32 / LilyGO.
*   `bibrai_spatial.py` : Le prototype Python de la logique de décodage.
*   `BIBRAI_Spatial_Structure.md` : La documentation technique détaillée.
