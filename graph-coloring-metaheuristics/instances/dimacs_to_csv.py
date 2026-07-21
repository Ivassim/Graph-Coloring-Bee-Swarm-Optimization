import csv
import os

# Liste des fichiers d'entrée
input_files = ["test1.txt", "test2.txt", "test3.txt", "test4.txt"]



# Parcourir chaque fichier d'entrée
for input_file in input_files:
    # Chemin complet du fichier d'entrée
    
    
    # Définir le nom du fichier de sortie
    output_file = input_file.replace(".txt", ".csv")
    
    # Ouvrir le fichier d'entrée et le fichier de sortie
    with open(input_file, "r") as fin, open(output_file, "w", newline='') as fout:
        writer = csv.writer(fout)
        
        for line in fin:
            parts = line.strip().split()
            if not parts:
                continue
            
            if parts[0] == "p":
                # Écrire l'en-tête telle quelle
                writer.writerow(parts)
            elif parts[0] == "e" and len(parts) == 3:
                # Extraire seulement les deux chiffres après "e"
                writer.writerow([parts[1], parts[2]])