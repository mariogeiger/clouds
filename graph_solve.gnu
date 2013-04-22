	set terminal pdf
	set output 'graph_wind.pdf'

	file = 'solve.dat'
	z = 5
	y = 15
	unset key
#	plot [-1:30][-1:30] file u ($2 == y ? $1 : 1/0):3:4 w p pal
#	plot [-1:30][-1:30] file u ($3 == z ? $1 : 1/0):2:($5 == 0 ? 1/0 : $5) w p pal
	
	set dgrid3d 30,30
	set view map
	set contour
	unset surface
	unset clabel
	set cntrp level incr -200, 10, -10
#	splot [-1:30][-1:30] file u ($2 == y ? $1 : 1/0):3:4 w l
	set cntrp level incr -95, 5, 95
# 	splot [-1:30][-1:30] file u ($3 == z ? $1 : 1/0):2:($5 == 0 ? 1/0 : $5) w l
	
	a = 5e-2
	z = 5
	y = 15
	unset key
	set size square
#	p [-1:30][-1:30] file u ($2 == y ? $1 : 1/0):3:9 w p pal
#	p [-1:30][-1:30] file u ($3 == z ? $1 : 1/0):2:9 w p pal
#	p [-1:30][-1:30] file u 1:3:($2 == y ? a*$6 : 1/0):(a*$8) w vect head fill
#	p [-1:30][-1:30] file u 1:2:($3 == z ? a*$6 : 1/0):(a*$7) w vect head fill
	sp file u 1:2:3:($9 > 700 ? a*$6 : 1/0):(a*$7):(a*$8) w vect
	
