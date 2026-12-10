mkdir sequence

i=0
while IFS= read -r f; do
    printf -v nom "sequence/frame_%05d.png" "$i"
    ln -s "../$f" "$nom"
    ((i++))
done < <(printf '%s\n' frame\ *.png | sort -V)

ffmpeg -framerate 10 \
       -i sequence/frame_%05d.png \
       -filter_complex "[0:v]split[a][b];[a]palettegen[p];[b][p]paletteuse[v]" \
       -map "[v]" \
       -loop 0 nuage.mp4

rm -rf *.png
rm -rf sequence

