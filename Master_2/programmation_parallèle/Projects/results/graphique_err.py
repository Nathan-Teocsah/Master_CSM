import numpy as np
import matplotlib.pyplot as plt

plt.close('all')

fichiers = [
    "erreur position"
]

donnees = []

for fichier in fichiers:
    print("\n--> Ouverture du fichier '", fichier,"'")

    data = np.loadtxt(fichier)
    donnees.append(data)

plt.figure()
plt.plot(donnees[0][:, 1])
plt.xlabel("Itérations")
plt.ylabel("Erreur")
plt.legend()
plt.grid()
plt.savefig("erreur_position.png", dpi=300, bbox_inches="tight")