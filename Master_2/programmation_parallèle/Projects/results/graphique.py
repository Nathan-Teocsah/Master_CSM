
import numpy as np
import matplotlib.pyplot as plt

plt.close('all')

fichiers = [
    "Energie cinetique",
    "Energie potentielle",
    "Energie totale",
    "Moment cinetique",
    "Quantite de mouvement",
    "Rayon RMS"
]

donnees = []

for fichier in fichiers:
    print("\n--> Ouverture du fichier", fichier)

    data = np.loadtxt(fichier)
    donnees.append(data)

plt.figure()

plt.plot(donnees[0][:, 1], label="Energie cinétique")
plt.plot(donnees[1][:, 1], label="Energie potentielle")
plt.plot(donnees[2][:, 1], label="Energie totale")

plt.xlabel("Itérations")
plt.ylabel("Énergie")
plt.grid()
plt.title("Evolution de l'énergie du nuage de particules")
plt.legend()


plt.figure()
plt.plot(donnees[3][:, 1])
plt.xlabel("Itérations")
plt.ylabel("||L(t)-L_0||")
plt.grid()
plt.title("Evolution de ||Moment cinetique - Moment cinetique(0)||")
plt.legend()

plt.figure()
plt.plot(donnees[4][:, 1])
plt.xlabel("Itérations")
plt.ylabel("||P(t)-P_0||")
plt.grid()
plt.title("Evolution de ||Quantite de mouvement - Quantite de mouvement(0)||")
plt.legend()

plt.figure()
plt.plot(donnees[5][:, 1])
plt.xlabel("Itérations")
plt.ylabel("Distance (en m.)")
plt.grid()
plt.title("Evolution de du Rayon RMS")
plt.legend()
plt.show()
