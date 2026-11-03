#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <sstream>
#include <cctype>
#include <algorithm>

using namespace std;

// 🚩 Drapeaux de langue
const unsigned char CODE_LANGUE = 0x7F;
const unsigned char LANG_FR = 0x01;
const unsigned char LANG_EN = 0x02;

// 📚 Dictionnaire FRANÇAIS (Kanji FR)
map<unsigned char, string> DICTIONNAIRE_FR = {
    {0x80, "LE"}, {0x81, "LA"}, {0x82, "LES"}, {0x83, "DE"}, {0x84, "DES"},
    {0x85, "UN"}, {0x86, "UNE"}, {0x87, "ET"}, {0x88, "EST"}, {0x89, "EN"},
    {0x8A, "QUE"}, {0x8B, "QUI"}, {0x8C, "DANS"}, {0x8D, "POUR"}, {0x8E, "PAS"},
    {0x8F, "SUR"}, {0x90, "AU"}, {0x91, "CE"}, {0x92, "IL"}, {0x93, "ELLE"},
    {0x94, "NOUS"}, {0x95, "VOUS"}, {0x96, "ILS"}, {0x97, "JE"}, {0x98, "TU"},
    {0x99, "URGENCE"}, {0x9A, "SOS"}, {0x9B, "AIDE"}, {0x9C, "BLESSE"}, {0x9D, "MORT"},
    {0x9E, "VIVANT"}, {0x9F, "SECOURS"}, {0xA0, "MEDECIN"}, {0xA1, "HOPITAL"},
    {0xA2, "FEU"}, {0xA3, "EAU"}, {0xA4, "NOURRITURE"}, {0xA5, "DANGER"}, {0xA6, "ABRI"},
    {0xA7, "NORD"}, {0xA8, "SUD"}, {0xA9, "ORIENT"}, {0xAA, "OUEST"}, {0xAB, "ICI"},
    {0xAC, "LOIN"}, {0xAD, "PROCHE"}, {0xAE, "GAUCHE"}, {0xAF, "DROITE"},
    {0xB0, "DEDANS"}, {0xB1, "DEHORS"}, {0xB2, "MAISON"}, {0xB3, "VILLE"},
    {0xB4, "ROUTE"}, {0xB5, "PONT"},
    {0xB6, "JOUR"}, {0xB7, "NUIT"}, {0xB8, "HEURE"}, {0xB9, "MATIN"}, {0xBA, "SOIR"},
    {0xBB, "FROID"}, {0xBC, "CHAUD"}, {0xBD, "PLUIE"}, {0xBE, "VENT"}, {0xBF, "TEMPS"},
    {0xC0, "BESOIN"}, {0xC1, "VOIR"}, {0xC2, "VENIR"}, {0xC3, "PARTIR"}, {0xC4, "RESTER"},
    {0xC5, "ENVOYER"}, {0xC6, "RECEVOIR"}, {0xC7, "AVEC"}, {0xC8, "SANS"}, {0xC9, "TOUT"},
    {0xCA, "RIEN"}, {0xCB, "PLUS"}, {0xCC, "MOINS"}, {0xCD, "ATTENDRE"},
    {0xCE, "ZERO"}, {0xCF, "DEUX"}, {0xD0, "TROIS"}, {0xD1, "QUATRE"}, {0xD2, "CINQ"},
    {0xD3, "SIX"}, {0xD4, "SEPT"}, {0xD5, "HUIT"}, {0xD6, "NEUF"}, {0xD7, "DIX"},
    {0xD8, "ETRE"}, {0xD9, "AVOIR"}, {0xDA, "FAIRE"}, {0xDB, "DIRE"}, {0xDC, "POUVOIR"},
    {0xDD, "VOULOIR"}, {0xDE, "DEVOIR"}, {0xDF, "SAVOIR"},
    {0xE0, "HOMME"}, {0xE1, "FEMME"}, {0xE2, "ENFANT"}, {0xE3, "BLESSURE"}, {0xE4, "CADAVRE"},
    {0xE5, "VIE"}, {0xE6, "ANIMAL"}, {0xE7, "CHIEN"}, {0xE8, "CHAT"}, {0xE9, "OISEAU"}, {0xEA, "POISSON"},
    {0xEB, "MANGER"}, {0xEC, "BOIRE"}, {0xED, "DORMIR"}, {0xEE, "MARCHER"}, {0xEF, "COURIR"},
    {0xF0, "NAGER"}, {0xF1, "VOLER"}, {0xF2, "OUVRIR"}, {0xF3, "FERMER"}, {0xF4, "PRENDRE"},
    {0xF5, "DONNER"}, {0xF6, "CHERCHER"}, {0xF7, "TROUVER"},
    {0xF8, "GRAND"}, {0xF9, "PETIT"}, {0xFA, "HAUT"}, {0xFB, "BAS"}, {0xFC, "LONG"},
    {0xFD, "COURT"}, {0xFE, "LOURD"}, {0xFF, "LEGER"}
};

// 📚 Dictionnaire ANGLAIS (Kanji EN - OTAN/Secours)
map<unsigned char, string> DICTIONNAIRE_EN = {
    {0x80, "THE"}, {0x81, "A"}, {0x82, "AN"}, {0x83, "OF"}, {0x84, "TO"},
    {0x85, "AND"}, {0x86, "IN"}, {0x87, "IS"}, {0x88, "IT"}, {0x89, "FOR"},
    {0x8A, "THAT"}, {0x8B, "WITH"}, {0x8C, "AS"}, {0x8D, "WAS"}, {0x8E, "ON"},
    {0x8F, "ARE"}, {0x90, "BE"}, {0x91, "AT"}, {0x92, "THIS"}, {0x93, "HAVE"},
    {0x94, "FROM"}, {0x95, "OR"}, {0x96, "ONE"}, {0x97, "HAD"}, {0x98, "BY"},
    {0x99, "EMERGENCY"}, {0x9A, "SOS"}, {0x9B, "HELP"}, {0x9C, "INJURED"}, {0x9D, "DEAD"},
    {0x9E, "ALIVE"}, {0x9F, "RESCUE"}, {0xA0, "DOCTOR"}, {0xA1, "HOSPITAL"},
    {0xA2, "FIRE"}, {0xA3, "WATER"}, {0xA4, "FOOD"}, {0xA5, "DANGER"}, {0xA6, "SHELTER"},
    {0xA7, "NORTH"}, {0xA8, "SOUTH"}, {0xA9, "EAST"}, {0xAA, "WEST"}, {0xAB, "HERE"},
    {0xAC, "FAR"}, {0xAD, "NEAR"}, {0xAE, "LEFT"}, {0xAF, "RIGHT"},
    {0xB0, "INSIDE"}, {0xB1, "OUTSIDE"}, {0xB2, "HOUSE"}, {0xB3, "CITY"},
    {0xB4, "ROAD"}, {0xB5, "BRIDGE"},
    {0xB6, "DAY"}, {0xB7, "NIGHT"}, {0xB8, "HOUR"}, {0xB9, "MORNING"}, {0xBA, "EVENING"},
    {0xBB, "COLD"}, {0xBC, "HOT"}, {0xBD, "RAIN"}, {0xBE, "WIND"}, {0xBF, "WEATHER"},
    {0xC0, "NEED"}, {0xC1, "SEE"}, {0xC2, "COME"}, {0xC3, "GO"}, {0xC4, "STAY"},
    {0xC5, "SEND"}, {0xC6, "RECEIVE"}, {0xC7, "WITH"}, {0xC8, "WITHOUT"}, {0xC9, "ALL"},
    {0xCA, "NOTHING"}, {0xCB, "MORE"}, {0xCC, "LESS"}, {0xCD, "WAIT"},
    {0xCE, "ZERO"}, {0xCF, "TWO"}, {0xD0, "THREE"}, {0xD1, "FOUR"}, {0xD2, "FIVE"},
    {0xD3, "SIX"}, {0xD4, "SEVEN"}, {0xD5, "EIGHT"}, {0xD6, "NINE"}, {0xD7, "TEN"},
    {0xD8, "BE"}, {0xD9, "HAVE"}, {0xDA, "DO"}, {0xDB, "SAY"}, {0xDC, "CAN"},
    {0xDD, "WANT"}, {0xDE, "MUST"}, {0xDF, "KNOW"},
    {0xE0, "MAN"}, {0xE1, "WOMAN"}, {0xE2, "CHILD"}, {0xE3, "WOUND"}, {0xE4, "CORPSE"},
    {0xE5, "LIFE"}, {0xE6, "ANIMAL"}, {0xE7, "DOG"}, {0xE8, "CAT"}, {0xE9, "BIRD"}, {0xEA, "FISH"},
    {0xEB, "EAT"}, {0xEC, "DRINK"}, {0xED, "SLEEP"}, {0xEE, "WALK"}, {0xEF, "RUN"},
    {0xF0, "SWIM"}, {0xF1, "FLY"}, {0xF2, "OPEN"}, {0xF3, "CLOSE"}, {0xF4, "TAKE"},
    {0xF5, "GIVE"}, {0xF6, "SEARCH"}, {0xF7, "FIND"},
    {0xF8, "BIG"}, {0xF9, "SMALL"}, {0xFA, "HIGH"}, {0xFB, "LOW"}, {0xFC, "LONG"},
    {0xFD, "SHORT"}, {0xFE, "HEAVY"}, {0xFF, "LIGHT"}
};

// Dictionnaires inversés (Mot -> Code)
map<string, unsigned char> INV_FR;
map<string, unsigned char> INV_EN;

void initialiser_dictionnaires_inverses() {
    for (auto const& [code, mot] : DICTIONNAIRE_FR) INV_FR[mot] = code;
    for (auto const& [code, mot] : DICTIONNAIRE_EN) INV_EN[mot] = code;
}

// Normalisation (Majuscules + Remplacement des accents basiques)
string normaliser_texte(string texte) {
    string resultat = "";
    for (char c : texte) {
        if (c == -61) continue; 
        if (c >= 0 && c < 128) {
            resultat += toupper(c);
        }
    }
    return resultat;
}

// Encodage BIBRAI
vector<unsigned char> encoder_bibrai(string texte, unsigned char langue) {
    vector<unsigned char> flux;
    flux.push_back(CODE_LANGUE);
    flux.push_back(langue);
    
    map<string, unsigned char>* dico_inv = (langue == LANG_FR) ? &INV_FR : &INV_EN;
    texte = normaliser_texte(texte);
    
    stringstream ss(texte);
    string mot;
    
    while (ss >> mot) {
        string mot_propre = mot;
        string ponctuation = "";
        
        size_t pos = mot.find_first_of(".,!?;:");
        if (pos != string::npos) {
            mot_propre = mot.substr(0, pos);
            ponctuation = mot.substr(pos);
        }

        if (dico_inv->find(mot_propre) != dico_inv->end()) {
            flux.push_back((*dico_inv)[mot_propre]);
        } else {
            for (char c : mot_propre) {
                flux.push_back((unsigned char)c);
            }
        }
        
        for (char c : ponctuation) {
            flux.push_back((unsigned char)c);
        }
    }
    return flux;
}

// Décodage BIBRAI
string decoder_bibrai(const vector<unsigned char>& flux) {
    string texte_final = "";
    string mot_en_cours = "";
    map<unsigned char, string>* dico_actif = &DICTIONNAIRE_FR;
    bool est_francais = true;
    
    for (size_t i = 0; i < flux.size(); ++i) {
        unsigned char octet = flux[i];
        
        if (octet == CODE_LANGUE) {
            if (i + 1 < flux.size()) {
                unsigned char langue_code = flux[i+1];
                if (langue_code == LANG_FR) {
                    dico_actif = &DICTIONNAIRE_FR;
                    est_francais = true;
                } else if (langue_code == LANG_EN) {
                    dico_actif = &DICTIONNAIRE_EN;
                    est_francais = false;
                }
                i++;
            }
            continue;
        }
        
        if (dico_actif->find(octet) != dico_actif->end()) {
            if (!mot_en_cours.empty()) {
                texte_final += mot_en_cours;
                mot_en_cours = "";
            }
            if (!texte_final.empty() && texte_final.back() != ' ') {
                texte_final += " ";
            }
            texte_final += (*dico_actif)[octet];
        } else {
            char c = (char)octet;
            if (c == '.' || c == ',' || c == '!' || c == '?' || c == ';' || c == ':') {
                if (!mot_en_cours.empty()) {
                    texte_final += mot_en_cours;
                    mot_en_cours = "";
                }
                if (est_francais && (c == '!' || c == '?' || c == ':' || c == ';')) {
                    if (!texte_final.empty() && texte_final.back() != ' ') {
                        texte_final += " ";
                    }
                }
                texte_final += c;
            } else {
                if (!texte_final.empty() && texte_final.back() != ' ' && mot_en_cours.empty()) {
                    texte_final += " ";
                }
                mot_en_cours += c;
            }
        }
    }
    
    if (!mot_en_cours.empty()) {
        texte_final += mot_en_cours;
    }
    
    return texte_final;
}

int main() {
    initialiser_dictionnaires_inverses();
    
    string phrase_fr = "L'equipe de secours est dans la maison. Le medecin est la !";
    cout << "--- TEST FRANCAIS ---" << endl;
    cout << "Original : " << phrase_fr << endl;
    vector<unsigned char> flux_fr = encoder_bibrai(phrase_fr, LANG_FR);
    cout << "Poids    : " << flux_fr.size() << " octets" << endl;
    cout << "Decode   : " << decoder_bibrai(flux_fr) << endl << endl;

    string phrase_en = "The rescue team is in the house. The doctor is here!";
    cout << "--- TEST ANGLAIS ---" << endl;
    cout << "Original : " << phrase_en << endl;
    vector<unsigned char> flux_en = encoder_bibrai(phrase_en, LANG_EN);
    cout << "Poids    : " << flux_en.size() << " octets" << endl;
    cout << "Decode   : " << decoder_bibrai(flux_en) << endl;

    return 0;
}
