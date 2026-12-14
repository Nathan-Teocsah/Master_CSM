# Problèmes à faire attentions
La diffusion numérique : si on utilise un schéma upwind il sera pas content (le prof) car ça introduira de la diffusion (un exemple est fournit pas un script généré par Claude.ai où on observe clairement une diffusion numérique)
Une alternative pour éviter ça est la méthode des marqueurs :
1. interpolation m -> g (k,Cp,\rho)
2. Résolution sur la grille
3. Déplacement des markers
4. Interpolation m-> g