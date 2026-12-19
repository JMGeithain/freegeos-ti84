COMMENT @%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

PROJECT:	Ti84 1.7 fuer FreeGEOS
FILE:		tsoft.asm - eigene Watcom-double-Stubs

DESCRIPTION:
	Der Watcom-Compiler macht aus double-Operatoren
	(+, -, *, /, Vergleiche, Umwandlungen) Aufrufe der
	Stubs TiFDA, TiFDS, TiFDM, TiFDD, TiFDC (Operand 2
	an SS:SI) und TiEDA, TiEDS, TiEDM, TiEDD, TiEDC
	(Operand 2 an ES:SI), dazu TiFDN, TiFDI4, TiI4FD
	und TiU4FD. Normalerweise stehen diese Stubs in der
	watcomc-Library und legen die Operanden auf den
	Float-Stapel der Math-Library - damit haengt jede
	Rechnung am Coprozessor-Pfad des Zielsystems. Auf
	Johannes' System lieferte dieser Weg 1+1 = 0 (1.3
	bis 1.5) bzw. falsches ERR:OVERFLOW (1.2), in
	Basebox stimmte er.

	ACHTUNG (1.7, Ursache gefunden): In 1.6 fehlte bei
	allen Stubs die public-Deklaration, die eigenen Stubs
	waren toter Code. Aber auch public allein reicht
	nicht: Glue linkt die watcomc-Library hartcodiert,
	sobald ein Watcom-FP-Extern (__FDA & Co.) referenziert
	wird (Tools/glue/pass1ms.c), und meldet dann doppelte
	Symbole. Darum heissen die eigenen Stubs TiFDA, TiFDS
	... (gleiche Laenge) und das Build-Skript
	tools/rename_stubs.py benennt die Referenzen im
	Compiler-Objekt entsprechend um, bevor Glue laeuft.
	Danach darf die fertige .geo watcomc nicht importieren
	(tools/check_imports.py prueft das vor der Uebergabe).

	Darum bringt Ti84 die Stubs selbst mit: Sie kopieren
	die Operanden in lokale Puffer und rufen die C-Helfer
	in ti84.goc, die in tsoft.goh rein ganzzahlig nach
	IEEE 754 rechnen. Kein Coprozessor, kein Float-
	Stapel, keine Math-/watcomc-Library im Rechenweg.
	Die .gp importiert math/watcomc deshalb nicht mehr;
	fehlt ein Stub, meldet der Glue-Linker das, statt
	still die Library zu nehmen.

	Aufrufkonvention der Stubs (wie in der Vorlage
	Library/Math/Compiler/WatcomC/watcomc.asm):
	Operand 1 in AX:BX:CX:DX (AX = hoechstes Wort),
	Operand 2 an SS:SI (__FD*) bzw. ES:SI (__ED*),
	Ergebnis in AX:BX:CX:DX, Vergleichsergebnis in AX
	(1 = groesser, -1 = kleiner, 0 = gleich). BP und DI
	bleiben erhalten, SI/DS/ES sichern wir ebenfalls.

	SPDX-License-Identifier: Apache-2.0
	2026 (c) Johannes Moeller, Syhra

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%@

include	geos.def
include	resource.def

TiDblAsm	struct
	TiDbl_w0	word
	TiDbl_w1	word
	TiDbl_w2	word
	TiDbl_w3	word
TiDblAsm	ends

; C-Helfer aus ti84.goc (Segment SoftCode, _far _pascal
; _export, darum Symbol gross ohne Unterstrich). Die
; extrn-Deklaration steht im Segment des Helfers, damit
; der Linker den Far-Aufruf richtig relokiert.
SoftCode	segment public 'CODE'
	extrn	TISOFTBINOP:far
	extrn	TISOFTCMPOP:far
	extrn	TISOFTTOI32OP:far
	extrn	TISOFTTOU32OP:far
	extrn	TISOFTFROMI32OP:far
SoftCode	ends

SoftStub	segment resource
	assume	cs:SoftStub
SetGeosConvention

; Grundrechenarten, Operand 2 an SS:SI (op: 0=+, 1=-, 2=*, 3=/)
TiFDA	proc	far
	uses	ds, es, si, di
opA	local	TiDblAsm
opB	local	TiDblAsm
opRes	local	TiDblAsm
	.enter
	cld		; DF=0 fuer rep movsw in den C-Helfern
	mov	opA.TiDbl_w0, dx
	mov	opA.TiDbl_w1, cx
	mov	opA.TiDbl_w2, bx
	mov	opA.TiDbl_w3, ax
	mov	ax, ss:[si]
	mov	opB.TiDbl_w0, ax
	mov	ax, ss:2[si]
	mov	opB.TiDbl_w1, ax
	mov	ax, ss:4[si]
	mov	opB.TiDbl_w2, ax
	mov	ax, ss:6[si]
	mov	opB.TiDbl_w3, ax
	push	ss
	lea	ax, opRes
	push	ax
	push	ss
	lea	ax, opA
	push	ax
	push	ss
	lea	ax, opB
	push	ax
	mov	ax, 0
	push	ax
	call	TISOFTBINOP
	mov	dx, opRes.TiDbl_w0
	mov	cx, opRes.TiDbl_w1
	mov	bx, opRes.TiDbl_w2
	mov	ax, opRes.TiDbl_w3
	.leave
	ret
TiFDA	endp
	public	TiFDA

TiFDS	proc	far
	uses	ds, es, si, di
opA	local	TiDblAsm
opB	local	TiDblAsm
opRes	local	TiDblAsm
	.enter
	cld		; DF=0 fuer rep movsw in den C-Helfern
	mov	opA.TiDbl_w0, dx
	mov	opA.TiDbl_w1, cx
	mov	opA.TiDbl_w2, bx
	mov	opA.TiDbl_w3, ax
	mov	ax, ss:[si]
	mov	opB.TiDbl_w0, ax
	mov	ax, ss:2[si]
	mov	opB.TiDbl_w1, ax
	mov	ax, ss:4[si]
	mov	opB.TiDbl_w2, ax
	mov	ax, ss:6[si]
	mov	opB.TiDbl_w3, ax
	push	ss
	lea	ax, opRes
	push	ax
	push	ss
	lea	ax, opA
	push	ax
	push	ss
	lea	ax, opB
	push	ax
	mov	ax, 1
	push	ax
	call	TISOFTBINOP
	mov	dx, opRes.TiDbl_w0
	mov	cx, opRes.TiDbl_w1
	mov	bx, opRes.TiDbl_w2
	mov	ax, opRes.TiDbl_w3
	.leave
	ret
TiFDS	endp
	public	TiFDS

TiFDM	proc	far
	uses	ds, es, si, di
opA	local	TiDblAsm
opB	local	TiDblAsm
opRes	local	TiDblAsm
	.enter
	cld		; DF=0 fuer rep movsw in den C-Helfern
	mov	opA.TiDbl_w0, dx
	mov	opA.TiDbl_w1, cx
	mov	opA.TiDbl_w2, bx
	mov	opA.TiDbl_w3, ax
	mov	ax, ss:[si]
	mov	opB.TiDbl_w0, ax
	mov	ax, ss:2[si]
	mov	opB.TiDbl_w1, ax
	mov	ax, ss:4[si]
	mov	opB.TiDbl_w2, ax
	mov	ax, ss:6[si]
	mov	opB.TiDbl_w3, ax
	push	ss
	lea	ax, opRes
	push	ax
	push	ss
	lea	ax, opA
	push	ax
	push	ss
	lea	ax, opB
	push	ax
	mov	ax, 2
	push	ax
	call	TISOFTBINOP
	mov	dx, opRes.TiDbl_w0
	mov	cx, opRes.TiDbl_w1
	mov	bx, opRes.TiDbl_w2
	mov	ax, opRes.TiDbl_w3
	.leave
	ret
TiFDM	endp
	public	TiFDM

TiFDD	proc	far
	uses	ds, es, si, di
opA	local	TiDblAsm
opB	local	TiDblAsm
opRes	local	TiDblAsm
	.enter
	cld		; DF=0 fuer rep movsw in den C-Helfern
	mov	opA.TiDbl_w0, dx
	mov	opA.TiDbl_w1, cx
	mov	opA.TiDbl_w2, bx
	mov	opA.TiDbl_w3, ax
	mov	ax, ss:[si]
	mov	opB.TiDbl_w0, ax
	mov	ax, ss:2[si]
	mov	opB.TiDbl_w1, ax
	mov	ax, ss:4[si]
	mov	opB.TiDbl_w2, ax
	mov	ax, ss:6[si]
	mov	opB.TiDbl_w3, ax
	push	ss
	lea	ax, opRes
	push	ax
	push	ss
	lea	ax, opA
	push	ax
	push	ss
	lea	ax, opB
	push	ax
	mov	ax, 3
	push	ax
	call	TISOFTBINOP
	mov	dx, opRes.TiDbl_w0
	mov	cx, opRes.TiDbl_w1
	mov	bx, opRes.TiDbl_w2
	mov	ax, opRes.TiDbl_w3
	.leave
	ret
TiFDD	endp
	public	TiFDD

; Grundrechenarten, Operand 2 an ES:SI
TiEDA	proc	far
	uses	ds, es, si, di
opA	local	TiDblAsm
opB	local	TiDblAsm
opRes	local	TiDblAsm
	.enter
	cld		; DF=0 fuer rep movsw in den C-Helfern
	mov	opA.TiDbl_w0, dx
	mov	opA.TiDbl_w1, cx
	mov	opA.TiDbl_w2, bx
	mov	opA.TiDbl_w3, ax
	mov	ax, es:[si]
	mov	opB.TiDbl_w0, ax
	mov	ax, es:2[si]
	mov	opB.TiDbl_w1, ax
	mov	ax, es:4[si]
	mov	opB.TiDbl_w2, ax
	mov	ax, es:6[si]
	mov	opB.TiDbl_w3, ax
	push	ss
	lea	ax, opRes
	push	ax
	push	ss
	lea	ax, opA
	push	ax
	push	ss
	lea	ax, opB
	push	ax
	mov	ax, 0
	push	ax
	call	TISOFTBINOP
	mov	dx, opRes.TiDbl_w0
	mov	cx, opRes.TiDbl_w1
	mov	bx, opRes.TiDbl_w2
	mov	ax, opRes.TiDbl_w3
	.leave
	ret
TiEDA	endp
	public	TiEDA

TiEDS	proc	far
	uses	ds, es, si, di
opA	local	TiDblAsm
opB	local	TiDblAsm
opRes	local	TiDblAsm
	.enter
	cld		; DF=0 fuer rep movsw in den C-Helfern
	mov	opA.TiDbl_w0, dx
	mov	opA.TiDbl_w1, cx
	mov	opA.TiDbl_w2, bx
	mov	opA.TiDbl_w3, ax
	mov	ax, es:[si]
	mov	opB.TiDbl_w0, ax
	mov	ax, es:2[si]
	mov	opB.TiDbl_w1, ax
	mov	ax, es:4[si]
	mov	opB.TiDbl_w2, ax
	mov	ax, es:6[si]
	mov	opB.TiDbl_w3, ax
	push	ss
	lea	ax, opRes
	push	ax
	push	ss
	lea	ax, opA
	push	ax
	push	ss
	lea	ax, opB
	push	ax
	mov	ax, 1
	push	ax
	call	TISOFTBINOP
	mov	dx, opRes.TiDbl_w0
	mov	cx, opRes.TiDbl_w1
	mov	bx, opRes.TiDbl_w2
	mov	ax, opRes.TiDbl_w3
	.leave
	ret
TiEDS	endp
	public	TiEDS

TiEDM	proc	far
	uses	ds, es, si, di
opA	local	TiDblAsm
opB	local	TiDblAsm
opRes	local	TiDblAsm
	.enter
	cld		; DF=0 fuer rep movsw in den C-Helfern
	mov	opA.TiDbl_w0, dx
	mov	opA.TiDbl_w1, cx
	mov	opA.TiDbl_w2, bx
	mov	opA.TiDbl_w3, ax
	mov	ax, es:[si]
	mov	opB.TiDbl_w0, ax
	mov	ax, es:2[si]
	mov	opB.TiDbl_w1, ax
	mov	ax, es:4[si]
	mov	opB.TiDbl_w2, ax
	mov	ax, es:6[si]
	mov	opB.TiDbl_w3, ax
	push	ss
	lea	ax, opRes
	push	ax
	push	ss
	lea	ax, opA
	push	ax
	push	ss
	lea	ax, opB
	push	ax
	mov	ax, 2
	push	ax
	call	TISOFTBINOP
	mov	dx, opRes.TiDbl_w0
	mov	cx, opRes.TiDbl_w1
	mov	bx, opRes.TiDbl_w2
	mov	ax, opRes.TiDbl_w3
	.leave
	ret
TiEDM	endp
	public	TiEDM

TiEDD	proc	far
	uses	ds, es, si, di
opA	local	TiDblAsm
opB	local	TiDblAsm
opRes	local	TiDblAsm
	.enter
	cld		; DF=0 fuer rep movsw in den C-Helfern
	mov	opA.TiDbl_w0, dx
	mov	opA.TiDbl_w1, cx
	mov	opA.TiDbl_w2, bx
	mov	opA.TiDbl_w3, ax
	mov	ax, es:[si]
	mov	opB.TiDbl_w0, ax
	mov	ax, es:2[si]
	mov	opB.TiDbl_w1, ax
	mov	ax, es:4[si]
	mov	opB.TiDbl_w2, ax
	mov	ax, es:6[si]
	mov	opB.TiDbl_w3, ax
	push	ss
	lea	ax, opRes
	push	ax
	push	ss
	lea	ax, opA
	push	ax
	push	ss
	lea	ax, opB
	push	ax
	mov	ax, 3
	push	ax
	call	TISOFTBINOP
	mov	dx, opRes.TiDbl_w0
	mov	cx, opRes.TiDbl_w1
	mov	bx, opRes.TiDbl_w2
	mov	ax, opRes.TiDbl_w3
	.leave
	ret
TiEDD	endp
	public	TiEDD

; Vergleich, Ergebnis in AX (1/-1/0)
TiFDC	proc	far
	uses	ds, es, si, di
opA	local	TiDblAsm
opB	local	TiDblAsm
	.enter
	cld		; DF=0 fuer rep movsw in den C-Helfern
	mov	opA.TiDbl_w0, dx
	mov	opA.TiDbl_w1, cx
	mov	opA.TiDbl_w2, bx
	mov	opA.TiDbl_w3, ax
	mov	ax, ss:[si]
	mov	opB.TiDbl_w0, ax
	mov	ax, ss:2[si]
	mov	opB.TiDbl_w1, ax
	mov	ax, ss:4[si]
	mov	opB.TiDbl_w2, ax
	mov	ax, ss:6[si]
	mov	opB.TiDbl_w3, ax
	push	ss
	lea	ax, opA
	push	ax
	push	ss
	lea	ax, opB
	push	ax
	call	TISOFTCMPOP
	.leave
	; Der Compiler wertet nicht nur AX aus, sondern auch
	; die Flags (jl/jz nach dem Aufruf, wie bei der
	; watcomc-Vorlage). cmp ax,0 setzt sie passend:
	; -1 = kleiner (SF), 0 = gleich (ZF), 1 = groesser.
	cmp	ax, 0
	ret
TiFDC	endp
	public	TiFDC

TiEDC	proc	far
	uses	ds, es, si, di
opA	local	TiDblAsm
opB	local	TiDblAsm
	.enter
	cld		; DF=0 fuer rep movsw in den C-Helfern
	mov	opA.TiDbl_w0, dx
	mov	opA.TiDbl_w1, cx
	mov	opA.TiDbl_w2, bx
	mov	opA.TiDbl_w3, ax
	mov	ax, es:[si]
	mov	opB.TiDbl_w0, ax
	mov	ax, es:2[si]
	mov	opB.TiDbl_w1, ax
	mov	ax, es:4[si]
	mov	opB.TiDbl_w2, ax
	mov	ax, es:6[si]
	mov	opB.TiDbl_w3, ax
	push	ss
	lea	ax, opA
	push	ax
	push	ss
	lea	ax, opB
	push	ax
	call	TISOFTCMPOP
	.leave
	; Der Compiler wertet nicht nur AX aus, sondern auch
	; die Flags (jl/jz nach dem Aufruf, wie bei der
	; watcomc-Vorlage). cmp ax,0 setzt sie passend:
	; -1 = kleiner (SF), 0 = gleich (ZF), 1 = groesser.
	cmp	ax, 0
	ret
TiEDC	endp
	public	TiEDC

; Negieren ist nur das Vorzeichenbit im hoechsten Wort.
TiFDN	proc	far
	xor	ax, 8000h
	ret
TiFDN	endp
	public	TiFDN

; double -> 32-Bit-Ganzzahl, Ergebnis in DX:AX
TiFDI4	proc	far
	uses	ds, es, si, di
opA	local	TiDblAsm
	.enter
	cld		; DF=0 fuer rep movsw in den C-Helfern
	mov	opA.TiDbl_w0, dx
	mov	opA.TiDbl_w1, cx
	mov	opA.TiDbl_w2, bx
	mov	opA.TiDbl_w3, ax
	push	ss
	lea	ax, opA
	push	ax
	call	TISOFTTOI32OP
	.leave
	ret
TiFDI4	endp
	public	TiFDI4

TiFDU4	proc	far
	uses	ds, es, si, di
opA	local	TiDblAsm
	.enter
	cld		; DF=0 fuer rep movsw in den C-Helfern
	mov	opA.TiDbl_w0, dx
	mov	opA.TiDbl_w1, cx
	mov	opA.TiDbl_w2, bx
	mov	opA.TiDbl_w3, ax
	push	ss
	lea	ax, opA
	push	ax
	call	TISOFTTOU32OP
	.leave
	ret
TiFDU4	endp
	public	TiFDU4

; 32-Bit-Ganzzahl in DX:AX -> double
TiI4FD	proc	far
	uses	ds, es, si, di
opOut	local	TiDblAsm
	.enter
	cld		; DF=0 fuer rep movsw in den C-Helfern
	mov	si, ax
	mov	di, dx
	push	ss
	lea	ax, opOut
	push	ax
	push	si
	push	di
	mov	ax, 0
	push	ax
	call	TISOFTFROMI32OP
	mov	dx, opOut.TiDbl_w0
	mov	cx, opOut.TiDbl_w1
	mov	bx, opOut.TiDbl_w2
	mov	ax, opOut.TiDbl_w3
	.leave
	ret
TiI4FD	endp
	public	TiI4FD

TiU4FD	proc	far
	uses	ds, es, si, di
opOut	local	TiDblAsm
	.enter
	cld		; DF=0 fuer rep movsw in den C-Helfern
	mov	si, ax
	mov	di, dx
	push	ss
	lea	ax, opOut
	push	ax
	push	si
	push	di
	mov	ax, 1
	push	ax
	call	TISOFTFROMI32OP
	mov	dx, opOut.TiDbl_w0
	mov	cx, opOut.TiDbl_w1
	mov	bx, opOut.TiDbl_w2
	mov	ax, opOut.TiDbl_w3
	.leave
	ret
TiU4FD	endp
	public	TiU4FD

SoftStub	ends
