# Dimanche 6 Décembre
- J'ai pris connaissance du schéma et imaginé un plan d'action pour le coder en "Serial"
- Création d'une classe "Particule" en C++ qui contiendra toutes les données nécessaire pour connaitre la position vitesse et accélération d'une particule
- Création d'une classe "cloud_particle" qui contient l'ensemble des particules à un instant donné
- Bug mineur dans la programmation : "Error: expression must be a modifiable lvalue" pour l'initialisation uniforme des particules dans une sphère de Rayon R.

# Lundi 7 décembre
- Le bug vient du fait que mes accesseurs renvoyaient une copie et pas une référence...
- Je croyais que la classe vector en C++ intégrait déjà un opérateur d'addition mais apparament non.
- Création d'une classe vect dérivée de la classe vector permettant d'éffectuer les opérations usuelles sur les vecteurs.
- Schéma numérique codé, reste plus qu'à effectuer des test dessus et créer une fonction membre pour enregistrer les données.
