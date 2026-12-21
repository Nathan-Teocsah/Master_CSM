
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <cctype>

#include "TFourier.h"

using namespace std;

const double EPSILON = 1e-8;

//-----------------------------------------
// Suppression des espaces
//-----------------------------------------

string trim(const string& s){
    size_t debut = s.find_first_not_of(" \t\r\n");
    if (debut == string::npos)
        return "";
    size_t fin = s.find_last_not_of(" \t\r\n");
    return s.substr(debut, fin - debut + 1);
}

//-----------------------------------------
// Conversion d'une chaine en Complexe
//-----------------------------------------

Complexe lireComplexe(string s)
{
    s = trim(s);
    if (s.empty())
        throw runtime_error("Coefficient vide");

    // Coefficient reel
    if (s.back() != 'i')
        return Complexe(stod(s), 0);

    // Suppression du i
    s.pop_back();

    // Recherche du signe separant partie reelle
    // et partie imaginaire
    size_t pos = string::npos;

    for (size_t k = 1; k < s.size(); k++)
        if (s[k] == '+' || s[k] == '-')
            pos = k;

    double re = 0;
    double im = 0;

    if (pos == string::npos)
    {
        if (s.empty() || s == "+")
            im = 1;
        else if (s == "-")
            im = -1;
        else
            im = stod(s);
    }
    else
    {
        re = stod(s.substr(0, pos));
        string partieImaginaire = s.substr(pos);
        if (partieImaginaire == "+")
            im = 1;
        else if (partieImaginaire == "-")
            im = -1;
        else
            im = stod(partieImaginaire);
    }
    return Complexe(re, im);
}

//-----------------------------------------
// Lecture d'une liste de coefficients
//-----------------------------------------

vector<Complexe> lireListe(string s){
    vector<Complexe> resultat;
    stringstream flux(s);
    string coefficient;
    while (getline(flux, coefficient, ','))
        resultat.push_back(lireComplexe(coefficient));
    return resultat;
}

//-----------------------------------------
// Lecture d'une ligne du fichier
//-----------------------------------------

void lireTest(const string& ligne,vector<Complexe>& z, vector<Complexe>& y,vector<Complexe>& p){
    stringstream flux(ligne);
    string partie1, partie2, partie3;
    if (!getline(flux, partie1, ';') || !getline(flux, partie2, ';') || !getline(flux, partie3, ';'))
        throw runtime_error("Format de ligne incorrect");

    z = lireListe(partie1);
    y = lireListe(partie2);
    p = lireListe(partie3);

    if (z.empty() || y.empty() || p.empty())
        throw runtime_error("Liste de coefficients vide");
}

//-----------------------------------------
// Comparaison de deux polynomes
//-----------------------------------------

bool comparerPolynomes(const Polynome& P,const Polynome& Q){
    size_t taille = max(P.size(), Q.size());

    for (size_t k = 0; k < taille; k++)
    {
        double reP = (k < P.size()) ? P[k].real() : 0;
        double imP = (k < P.size()) ? P[k].imag() : 0;

        double reQ = (k < Q.size()) ? Q[k].real() : 0;
        double imQ = (k < Q.size()) ? Q[k].imag() : 0;

        if (abs(reP - reQ) > EPSILON || abs(imP - imQ) > EPSILON)
            return false;
    }
    return true;
}

//-----------------------------------------
// Affichage d'un resultat
//-----------------------------------------

void afficherResultat(const string& nom, const Polynome& resultat, const Polynome& attendu){
    bool correct = comparerPolynomes(resultat, attendu);
    cout << "  " << nom << " : ";
    if (correct)
        cout << "OK";
    else
        cout << "ECHEC";
    cout << endl;
}

//-----------------------------------------
// Tests des produits
//-----------------------------------------

int testProdPol(FTVector& V1,FTVector& V2,FTVector& attendu){
    cout << "Construction P1..." << endl;
    Polynome P1(V1);

    cout << "Construction P2..." << endl;
    Polynome P2(V2);

    cout << "Construction R..." << endl;
    Polynome R(attendu);

    cout << "Produit naif P*Q..." << endl;
    Polynome P1P2n = P1.prodNaif(P2);

    cout << "Produit naif Q*P..." << endl;
    Polynome P2P1n = P2.prodNaif(P1);

    cout << "Operateur P*Q..." << endl;
    Polynome P1P2 = P1 * P2;

    cout << "Operateur Q*P..." << endl;
    Polynome P2P1 = P2 * P1;

    cout << "FFT P*Q..." << endl;
    Polynome P1P2p = prod2PolyFFT(P1, P2);

    cout << "FFT Q*P..." << endl;
    Polynome P2P1p = prod2PolyFFT(P2, P1);

    cout << "Toutes les multiplications sont terminees." << endl;

    int reussis = 0;

    cout << "  Resultats :" << endl;

    afficherResultat("Naif P*Q", P1P2n, R);
    reussis += comparerPolynomes(P1P2n, R);

    afficherResultat("Naif Q*P", P2P1n, R);
    reussis += comparerPolynomes(P2P1n, R);

    afficherResultat("Operateur P*Q", P1P2, R);
    reussis += comparerPolynomes(P1P2, R);

    afficherResultat("Operateur Q*P", P2P1, R);
    reussis += comparerPolynomes(P2P1, R);

    afficherResultat("FFT P*Q", P1P2p, R);
    reussis += comparerPolynomes(P1P2p, R);

    afficherResultat("FFT Q*P", P2P1p, R);
    reussis += comparerPolynomes(P2P1p, R);

    return reussis;
}

//-----------------------------------------
// Programme principal
//-----------------------------------------

int main()
{
    ifstream fichier("tests");

    if (!fichier.is_open())
    {
        cerr << "Impossible d'ouvrir 'tests'" << endl;
        return 1;
    }

    string ligne;

    int numeroTest = 0;
    int totalReussis = 0;
    int totalEchecs = 0;

    while (getline(fichier, ligne))
    {
        ligne = trim(ligne);
        numeroTest++;

        cout << "\n------------------------" << endl;
        cout << "TEST " << numeroTest << endl;
        cout << "------------------------" << endl;

        try
        {
            vector<Complexe> z, y, p;

            lireTest(ligne, z, y, p);

            // Construction des vecteurs
            FTVector V1(z);
            FTVector V2(y);
            FTVector Vattendu(p);

            cout << "Degre de P : " << z.size()-1 << endl;
            cout << "Degre de Q : " << y.size()-1 << endl;

            int reussis = testProdPol(V1, V2, Vattendu);

            totalReussis += reussis;
            totalEchecs += 6 - reussis;
        }
        catch (const exception& e)
        {
            cout << "ERREUR DE LECTURE : " << e.what() << endl;
            totalEchecs += 6;
        }
    }

    fichier.close();

    cout << "\n================================" << endl;
    cout << "BILAN FINAL" << endl;
    cout << "================================" << endl;

    cout << "Nombre de tests : " << numeroTest << endl;
    cout << "Comparaisons reussies : " << totalReussis << endl;
    cout << "Comparaisons echouees : " << totalEchecs << endl;

    cout << "================================" << endl;

    return (totalEchecs == 0) ? 0 : 1;
}
