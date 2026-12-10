	.global putchar
	.code
putchar:
	LX 0,0(3)
	WIO LPT
	BIX 1,0
