set terminal pngcairo size 1400,420
set output 'data/signal_002.png'
set datafile separator ','
set grid
set xlabel 't (s)'
set ylabel 'V'
set key left top
set yrange [-6:6]
set title 'Signal'
plot 'data/signal_002.csv' using 1:2 with lines title 'v(t)'
