# La table de correspondance gravée chez le client
TABLE_URGENCE = {
    1: "TSUNAMI",
    2: "ORAGE",
    3: "VOLCAN",
    4: "SEISME",
    5: "INONDATION",
    6: "INCENDIE"
}

# Nos formes spatiales (représentées ici par des codes espacés en binaire)
FORMES = {
    1: 0b00001111, # Code pour le 1 (Tsunami)
    2: 0b00110011, # Code pour le 2 (Orage)
    3: 0b01010101, # Code pour le 3 (Volcan)
    4: 0b10101010, # Code pour le 4 (Séisme)
    5: 0b11110000, # Code pour le 5 (Inondation)
    6: 0b11001100  # Code pour le 6 (Incendie)
}

def decoder_message(recu):
    # Si on reçoit le code exact
    for numero, forme in FORMES.items():
        if recu == forme:
            return f"Message clair : {TABLE_URGENCE[numero]}"
            
    # Si le réseau a modifié 1 bit (on cherche la forme la plus proche)
    erreurs_min = 8
    meilleur_numero = None
    
    for numero, forme in FORMES.items():
        diff = bin(recu ^ forme).count('1')
        if diff < erreurs_min:
            erreurs_min = diff
            meilleur_numero = numero
            
    if erreurs_min <= 1:
        return f"Corrigé (1 erreur) : {TABLE_URGENCE[meilleur_numero]}"
    else:
        return "ERREUR : Signal trop bruité, je refuse de deviner."
