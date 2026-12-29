import numpy as np
import matplotlib.pyplot as plt

plt.close('all')

fichiers = [
    "Energie cinetique_1",
    "Energie cinetique_4",
    "Energie totale_1",
    "Energie totale_4",
    "Rayon RMS_1",
    "Rayon RMS_4"
]

donnees = []

for fichier in fichiers:
    print("\n--> Ouverture du fichier '", fichier,"'")

    data = np.loadtxt(fichier)
    donnees.append(data)
    
plt.figure()
plt.plot(donnees[0][:, 1], label="1 coeur")
plt.plot(donnees[1][:, 1], label="4 coeurs")
plt.xlabel("Itérations")
plt.ylabel("Énergie")
plt.legend()
plt.grid()
plt.savefig("comparaison_energie_cinetic.png", dpi=300, bbox_inches="tight")

plt.figure()
plt.plot(donnees[2][:, 1], label="1 coeur")
plt.plot(donnees[3][:, 1], label="4 coeurs")
plt.xlabel("Itérations")
plt.ylabel("Énergie")
plt.legend()
plt.grid()
plt.savefig("comparaison_energie.png", dpi=300, bbox_inches="tight")

plt.figure()
plt.plot(donnees[4][:, 1], label="1 coeur")
plt.plot(donnees[5][:, 1], label="4 coeurs")
plt.xlabel("Itérations")
plt.ylabel("distance (m.)")
plt.legend()
plt.grid()
plt.savefig("comparaison_RMS.png", dpi=300, bbox_inches="tight")