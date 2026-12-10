	.global getchar
	.code
getchar:
	RIO CR
	CMP 0,0
	BNZ done
	LDI 0,65535
done:
	BIX 1,0
