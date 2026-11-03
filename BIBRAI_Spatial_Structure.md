# 🧩 BIBRAI Ultra-Light : Structure Spatiale et Codes d'Urgence

## 🎯 Le Concept
Cette version de BIBRAI résout le problème de la perte de bits sur les réseaux très dégradés (BLE, LoRa). 
Au lieu d'envoyer un message long et complexe, on envoie un **code court** qui correspond à une table d'urgence gravée chez le récepteur (ex: 1 = Tsunami, 2 = Orage).

Pour éviter qu'un bit perdu ne transforme un "Tsunami" en "Orage", les codes sont **espacés en binaire** (Distance de Hamming). Le récepteur peut ainsi détecter et corriger les erreurs légères, et refuse de deviner si le signal est trop bruité.

## 💻 Implémentation C++ (Validée sur LilyGO ESP32-S3)

```cpp
#include <Arduino.h>

// 1. La table de correspondance (les urgences)
const char* TABLE_URGENCE[] = {
    "INCONNU", "TSUNAMI", "ORAGE", "VOLCAN", "SEISME", "INONDATION", "INCENDIE"
};

// 2. Les codes spatiaux (espacement binaire pour la correction d'erreur)
const unsigned char FORMES[] = {
    0x00,       // Index 0 (Inutilisé)
    0x0F,       // Tsunami  (0000 1111)
    0x33,       // Orage    (0011 0011)
    0x55,       // Volcan   (0101 0101)
    0xAA,       // Seisme   (1010 1010)
    0xF0,       // Inondation (1111 0000)
    0xCC        // Incendie (1100 1100)
};

// 3. Fonction pour compter les erreurs (bits différents)
int calculer_erreurs(unsigned char recu, unsigned char attendu) {
    unsigned char diff = recu ^ attendu; // XOR
    int erreurs = 0;
    while (diff > 0) {
        if (diff & 1) erreurs++;
        diff >>= 1;
    }
    return erreurs;
}

// 4. Fonction de décodage (Refuser plutôt que mentir)
const char* decoder_message(unsigned char recu) {
    int erreurs_min = 8;
    int meilleur_numero = 0;
    
    // On cherche la forme la plus proche parmi les 6 urgences
    for (int i = 1; i <= 6; i++) {
        int diff = calculer_erreurs(recu, FORMES[i]);
        if (diff < erreurs_min) {
            erreurs_min = diff;
            meilleur_numero = i;
        }
    }
    
    // Si l'erreur est de 0 ou 1 bit, on corrige
    if (erreurs_min <= 1) {
        return TABLE_URGENCE[meilleur_numero];
    } else {
        // Sinon on refuse de deviner
        return "ERREUR : Signal trop bruite";
    }
}

// --- SETUP ESP32 ---
void setup() {
    Serial.begin(115200);
    // On attend que le moniteur série soit connecté
    while (!Serial) { delay(10); }
}

// --- LOOP ---
void loop() {
    Serial.println("--- TEST DES CODES D'URGENCE ---");

    // 1. Signal parfait
    Serial.print("Envoi parfait : ");
    Serial.println(decoder_message(FORMES[1])); // Doit afficher TSUNAMI

    // 2. Signal abîmé (on a perdu 1 bit)
    Serial.print("Envoi bruite (1 bit) : ");
    Serial.println(decoder_message(FORMES[1] ^ 0x01)); // Doit afficher TSUNAMI

    // 3. Signal totalement détruit
    Serial.print("Envoi detruit : ");
    Serial.println(decoder_message(0x00)); // Doit afficher ERREUR
    
    Serial.println("-------------------------");
    
    delay(3000); // On attend 3 secondes avant de recommencer
}
