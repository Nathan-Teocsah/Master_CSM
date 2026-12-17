# Dimanche 6 décembre
- J'ai pris connaissance du schéma et imaginé un plan d'action pour le coder en "Serial"
- Création d'une classe "Particule" en C++ qui contiendra toutes les données nécessaire pour connaitre la position vitesse et accélération d'une particule
- Création d'une classe "cloud_particle" qui contient l'ensemble des particules à un instant donné
- Bug mineur dans la programmation : "Error: expression must be a modifiable lvalue" pour l'initialisation uniforme des particules dans une sphère de Rayon R.

# Lundi 7 décembre
- Le bug vient du fait que mes accesseurs renvoyaient une copie et pas une référence...
- Je croyais que la classe vector en C++ intégrait déjà un opérateur d'addition mais apparament non.
- Création d'une classe vect dérivée de la classe vector permettant d'éffectuer les opérations usuelles sur les vecteurs.
- Schéma numérique codé, reste plus qu'à effectuer des test dessus et créer une fonction membre pour enregistrer les données.
- Pourquoi n'y a t'il pas un signe moins devant la formule de l'énergie potentielle ?

# Mardi 8 décembre
- bug dans le programme, les distances maximums entre les points à l'initialisation sont de 0...
- bug trouvé : j'ai mal initialisé mes vecteurs 3d dans ma classe vect3 par contre les distances divergent (comme s'il y avait une répulsion) :
il semble que que le nuage de point s'étale sur l'axe des z et s'applatti dans le plan (x,y)
- bugs trouvés : 
1. mauvaise implémentation de l'intégrateur numérique de Verlet en vitesse (mais je ne sais toujours pas pourquoi le nuage s'étalais le long de l'axe des z) : je calculais certes toutes les nouvelle positions avant l'accélération mais je calculais ensuite une par une accélération et vitesse alors qu'il fallait calculer toutes les accélérations d'abord puis les vitesses.
2. la formule pour la force dans le poly est fausse c'est r_j-r_i et r_i-r_j dans (1).

# Mercredi 9 décembre
- programme serial terminé et fonctionnel (l'énergie est conservée) et on a bien un effondrement à t=1.11 environ, on observe de plus une expension après l'effondrement du nuage.

# Jeudi 10 décembre
- Structuration du code et création d'un makefile
- Création d'une version du code compatible sans utilisation de la librairie open3d

# Mardi 15 décembre
- Réflexion sur la mise en place de la stratégie de parallélisation en anneau et réflexion sur la manière de la rendre compatible avec la structure du code
- Choses importantes et lourdes à modifier : les informations transmises doivent être contigues en mémoire donc s'il y a k particule, on doit avoir un tableau de 10n double contigue en mémoire (10 = 3*(3D)+1 = {x(3D),y(3D),z(3D),m(1D))}
- Mise à jour effectué : maintenant l'ensemble des données sur les particules sont stockées dans un tableau contigu d'une ligne de 10*nombre_particule.

# Mercredi 16 décembre
- Algorithme en anneau implémenté sour la forme d'un opérateur agissant sur un opérateur (pouvant calculer accélération, énergie cinétique,etc. sur le tampon)
- Tout a été codé sans problème (environ 4h pour convertir en calcul parrallèle), quelques erreurs de codes provoquant un segmentation fault, qui ont étés corrigés (dont une à l'aide de ChatGPT car je ne trouvais pas l'origine, je lui ais juste donné la zone du code concernée et la sortie du terminal (code que j'ai compilé avec -sanitize=address)
- Le code compile et semble donner des résultats équivalents à ce qui a été trouvé auparavant. Cependant à l'aide de -fsanitize=address je vois qu'il y a des fuites mémoire que je vais essayer de corriger.
# Jeudi 17 décembre
- (6h30) dans le train en direcion de mon alternance : les fuites mémoires (qui n'étaient pas présente dans la version "série" de nbody) semble venir de MPI.
- Repérage d'un autre problème de programmation : le tampon n'est jamais mis à jour !!
- Tampon mis à jour et correction de taille des tampon qui provoquait un bug si le nombre de particule n'était pas un multiple de 4.
- La fuite mémoire semble être dû à MPI exclusivement et pas au code : lorsque je test avec un exemple minimum pour MPI, il y a des fuites mémoire.
- La programmation du projet est donc fini.
