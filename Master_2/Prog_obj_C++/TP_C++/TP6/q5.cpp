
#include <iostream>
#include <map>
#include <string>

using namespace std;

// Fonction qui recherche et affiche un message d'erreur
void afficherErreur(const map<int, string>& erreurs, int numero)
{
    map<int, string>::const_iterator it = erreurs.find(numero);
    if (it != erreurs.end())
        cout << "Erreur numero " << numero << " : " << it->second << endl;
    else
        cout << "Erreur inconnue : le numero " << numero << " n'existe pas." << endl;
}

int main(){
    map<int, string> erreurs;

    erreurs[1] = "Division par zero";
    erreurs[2] = "Fichier introuvable";
    erreurs[3] = "Depassement de memoire";
    erreurs[4] = "Valeur incorrecte";
    erreurs[5] = "Erreur de connexion";

    int numero;

    cout << "Entrez un numero d'erreur (0 pour quitter) : ";
    cin >> numero;

    while (numero != 0)
    {
        afficherErreur(erreurs, numero);
        cout << "\nEntrez un autre numero (0 pour quitter) : ";
        cin >> numero;
    }
    cout << "Fin du programme." << endl;
}

