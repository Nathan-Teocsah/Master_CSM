set title 'Rayon RMS'
set xlabel 'Indice'
set ylabel 'Valeur'
set grid
plot 'donnees.dat' using 1:2 with linespoints linewidth 2 notitle
