set terminal pngcairo size 1200,400
set output 'data/signal_001.png'
set datafile separator ','
set grid
set xlabel 't (s)'
set ylabel 'V'
set title 'Signal'
plot 'data/signal.csv' using 1:2 with lines title 'v(t)'
