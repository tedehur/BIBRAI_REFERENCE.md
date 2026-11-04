# 🧱 BRIBRAILLE - Le Langage Binaire Spatial (Fondation)

## 1. La Philosophie : L'Écriture Machine Pure
L'informatique moderne repose sur des dérives humaines : l'ASCII et l'UTF-8. Ces standards ont été conçus pour que les humains puissent lire du texte à l'écran, en gaspillant de l'espace et en ajoutant des couches inutiles.

BRIBRAILLE (Binaire + Braille) est une **écriture native pour la machine**. 
*   **Le principe** : 1 Octet = 1 Forme.
*   **Le but** : Éliminer l'espace gaspillé, utiliser un binaire le plus simple et direct possible, et permettre à la machine de lire l'information par une simple comparaison de formes, sans réflexion algorithmique.

## 2. La Structure : La Cellule Auto-Porteuse (3x3)
L'information n'est pas portée par une longue suite linéaire (qui se décale au moindre bruit). Elle est portée par une **cellule spatiale de 9 bits** (inspirée du Braille) :
*   **La Couronne (8 bits)** : Représente le code de l'information (de 0 à 255).
*   **Le Centre (1 bit de parité)** : C'est le **Miroir Destructif**. Il calcule la parité XOR de la couronne.

**Le mécanisme mécanique :** 
La machine ne "réfléchit" pas. Elle superpose l'image reçue avec l'image gravée en mémoire. Si la forme est altérée par le réseau (un bit qui saute), le centre ne valide plus la couronne. La forme "explose" et tombe dans le **Vide**. Le message est rejeté. *Le système refuse de mentir.*

## 3. L'Organisation du Dictionnaire (Le Livre Gravé)
Chaque machine possède une table de correspondance gravée en dur (mémoire Flash), composée de 256 cases (les 256 formes). Ces cases sont réparties de manière logique :
*   **Les Kanjis (Mots entiers)** : 1 case = 1 mot (ex: "SOS", "MAISON", "TSUNAMI").
*   **L'Alphabet** : 26 cases pour les lettres, afin d'épeler les mots inconnus.
*   **Les Maths** : 10 cases pour les chiffres, et quelques symboles (+, -, =).
*   **Le Vide** : Toutes les cases non assignées. Si un code arrive et pointe vers le vide, il est rejeté.

## 4. L'Implémentation : Le Noyau d'Exécution (Rust)
Pour que la machine puisse lire ces formes, on utilise un micro-noyau d'exécution. Ce programme est chargé en mémoire et lit le flux binaire à la vitesse de l'horloge du processeur.

```rust
// =========================================================
// BRIBRAILLE - Le Noyau d'Exécution (Rust)
// =========================================================

struct DictionnaireBribraille {
    // Le Livre Gravé de 256 entrées (les caractères ou mots)
    formes: [char; 256], 
}

impl DictionnaireBribraille {
    fn nouveau() -> Self {
        let mut formes = ['?'; 256]; // Par défaut : le Vide ('?')
        
        // Exemple de gravure (Kanji + Alphabet)
        formes[0x5A] = 'S'; // SOS (simplifié pour l'exemple)
        formes[0x41] = 'A';
        
        Self { formes }
    }

    fn traduire(&self, forme_code: u8) -> char {
        // L'aiguillage mécanique direct : on lit la case
        self.formes[forme_code as usize]
    }
}

// Le Miroir Destructif (Comparaison de la forme)
fn executer_flux(flux_bits: &str, dictionnaire: &DictionnaireBribraille) {
    // On découpe le flux en blocs de 9 bits (8 bits + 1 parité)
    let bits: Vec<char> = flux_bits.chars().filter(|c| *c == '0' || *c == '1').collect();
    
    let mut i = 0;
    while i + 8 < bits.len() {
        let couronne_bits = &bits[i..i+8];
        let centre_bit = bits[i+8];
        
        // 1. Calcul de la parité (XOR mécanique)
        let mut couronne_valeur = 0u8;
        let mut count_ones = 0;
        
        for (j, bit) in couronne_bits.iter().enumerate() {
            if *bit == '1' {
                couronne_valeur |= 1 << (7 - j);
                count_ones += 1;
            }
        }
        
        let parite_attendue = if count_ones % 2 != 0 { '1' } else { '0' };

        // 2. Le Miroir Destructif (Rejet par le vide)
        if centre_bit == parite_attendue {
            // La forme est valide, on la transmet au dictionnaire
            let resultat = dictionnaire.traduire(couronne_valeur);
            if resultat != '?' {
                print!("{}", resultat); // Affiche la lettre ou le mot
            } else {
                print!("[VIDE]"); // Rejet : le code n'est pas gravé
            }
        } else {
            print!("[ERREUR]"); // Rejet : la forme est corrompue
        }
        
        i += 9; // On passe à la cellule suivante
    }
    println!();
}

fn main() {
    let dico = DictionnaireBribraille::nouveau();
    
    // Flux de test : forme 'A' (0x41) + parité + forme 'SOS' (0x5A) + parité + forme inconnue (0x00) + parité
    let flux = "01000001 1 01011010 0 00000000 0";
## 6. Le Schéma Visuel (L'Architecture Mémoire)

```text
┌────────────────────────────────────────────────────────────────────────┐
│ ESP32 - MÉMOIRE FLASH (Le Matériel)                                    │
│                                                                        │
│   ┌────────────────────────────────────────────────────────────────┐   │
│   │ 📦 PROGRAMME EN RUST (Le Cerveau / Le Petit Processeur)        │   │
│   │                                                                │   │
│   │  [ FONCTION 1 : LE PORTIER ]                                   │   │
│   │  Vérifie la forme (Miroir Destructif).                         │   │
│   │  Si le bit central est faux ➔ Le message tombe dans le VIDE.   │   │
│   │  Si le bit central est bon ➔ Il passe à la fonction 2.         │   │
│   │                                                                │   │
│   │  [ FONCTION 2 : L'INDEX ]                                      │   │
│   │  Prend l'octet validé comme numéro de case.                    │   │
│   │                                                                │   │
│   │  [ FONCTION 3 : LE DICTIONNAIRE ]                              │   │
│   │  Affiche le texte correspondant.                               │   │
│   └──────────────────────────┬─────────────────────────────────────┘   │
│                              │                                         │
│                              ▼                                         │
│   ┌──────────────────────┐        ┌──────────────────────┐             │
│   │   256 OCTETS (Dico)  │        │    256 MOTS (Dico)   │             │
│   │                      │        │                      │             │
│   │  [ 0x00 ] ➔ [ VIDE ] │        │  [ 0 ] ➔ "FIN"       │             │
│   │  [ 0x01 ] ➔ [ VIDE ] │        │  [ 1 ] ➔ "TSUNAMI"   │             │
│   │    ...     ...       │        │    ...     ...       │             │
│   │  [ 0x5A ] ◄──────────╬════════╬═►[ 90] ➔ "SOS"       │             │
│   │  [ 0x5B ] ➔ [ VIDE ] │        │  [ 91] ➔ "MAISON"    │             │
│   │    ...     ...       │        │    ...     ...       │             │
│   └──────────────────────┘        └──────────────────────┘             │
│                                                                        │
│   (Le bloc de gauche filtre)       (Le bloc de droite traduit)         │
└────────────────────────────────────────────────────────────────────────┘
    
    executer_flux(flux, &dico);
}
