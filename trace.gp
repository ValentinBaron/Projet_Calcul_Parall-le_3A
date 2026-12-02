it = 10

dt = 0.05
fichier = sprintf("solution/solution.%03d.dat", it)

set title sprintf("t = %g s", it*dt)
set xlabel "x"
set ylabel "y"
set size ratio -1
unset key

plot fichier using 2:3:4 with image