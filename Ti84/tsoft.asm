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

; Ein double als vier Worte in Speicherreihenfolge:
; w0 ist das niederwertigste Wort (Mantissen-Bits 0-15),
; w3 das hoechste mit Vorzeichen und Exponent. So liegt
; der Wert auch im Speicher (Little Endian) und so
; erwartet ihn der C-Helfer als TiDbl-Struct. In den
; Registern steht er umgekehrt: AX = w3 bis DX = w0.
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

; Ablauf jedes Grundrechen-Stubs (TiFDA ausfuehrlich,
; die anderen unterscheiden sich nur in op-Nummer und
; Segment von Operand 2):
;   1. uses/.enter sichern DS, ES, SI, DI und legen
;      einen BP-Rahmen mit drei lokalen 8-Byte-Puffern
;      (opA, opB, opRes) an; diese Register und BP
;      kommen unveraendert zum Aufrufer zurueck.
;   2. Operand 1 aus AX:BX:CX:DX in opA umsortieren
;      (DX = w0 zuerst), Operand 2 wortweise von SS:SI
;      nach opB kopieren, beide als Structs im Rahmen.
;   3. Far-Zeiger (SS plus Offset) auf opRes, opA, opB und die op-Nummer
;      in dieser Reihenfolge auf den Stapel legen
;      (Pascal-Konvention: links nach rechts, der
;      C-Helfer raeumt den Stapel selbst auf).
;   4. TISOFTBINOP rechnet ganzzahlig (tsoft.goh) und
;      schreibt das Ergebnis nach opRes.
;   5. opRes zurueck in AX:BX:CX:DX laden, .leave
;      stellt Rahmen und gesicherte Register wieder her.
; cld am Anfang: Das Richtungsflag koennte vom Aufrufer
; gesetzt sein; die C-Helfer kopieren mit rep movsw
; vorwaerts und brauchen DF = 0.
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

; Subtraktion: wie TiFDA, nur op = 1. Die Reihenfolge
; opA - opB stimmt, weil Operand 1 in opA und Operand 2
; in opB landet; vertauscht waere das Vorzeichen falsch.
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

; Multiplikation: wie TiFDA, nur op = 2.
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

; Division: wie TiFDA, nur op = 3 (opA / opB). Durch
; null teilen faengt der C-Helfer ab, nicht der Stub.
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

; Dieselben vier Operationen, aber Operand 2 liegt
; nicht auf dem Stapel (SS:SI), sondern in einem
; anderen Segment (ES:SI), etwa bei statischen oder
; far abgelegten Variablen. Welchen Stub der Compiler
; aufruft, entscheidet er nach dem Ablageort von
; Operand 2; der Ablauf danach ist identisch, nur das
; Segmentregister beim Kopieren von opB wechselt.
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

; Subtraktion mit Operand 2 an ES:SI, op = 1.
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

; Multiplikation mit Operand 2 an ES:SI, op = 2.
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

; Division mit Operand 2 an ES:SI, op = 3.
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

; Vergleich mit Operand 2 an ES:SI, sonst wie TiFDC
; einschliesslich des cmp ax,0 fuer die Flags.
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
; Kein C-Helfer noetig und keine Register sichern:
; Nur Bit 15 von AX (das Vorzeichen in w3) kippt,
; BX:CX:DX bleiben unveraendert. Das gilt auch fuer
; Null und Unendlich, weil nur das Vorzeichen wechselt.
TiFDN	proc	far
	xor	ax, 8000h
	ret
TiFDN	endp
	public	TiFDN

; double -> 32-Bit-Ganzzahl, Ergebnis in DX:AX
; Nur ein Operand und kein Ergebnispuffer: Der Helfer
; gibt die 32-Bit-Zahl als long in DX:AX zurueck,
; genau so, wie der Compiler sie erwartet. Abschneiden
; zur Null hin und das Verhalten bei zu grossen Werten
; stehen im C-Helfer (TiSoftToI32 in tsoft.goh).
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

; Wie TiFDI4, aber vorzeichenlos (TiSoftToU32); ein
; eigener Stub, weil der Compiler fuer unsigned
; einen anderen Namen aufruft als fuer signed.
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
; Umgekehrte Richtung: Die Ganzzahl kommt in DX:AX
; an, das double geht in AX:BX:CX:DX zurueck. Darum
; zuerst AX/DX nach SI/DI retten (SI/DI sind durch
; uses gesichert), denn AX wird fuer die Adresse von
; opOut gebraucht. Uebergeben werden opOut-Zeiger,
; niederes Wort, hohes Wort und 0 = vorzeichenbehaftet
; als getrennte Worte, damit die Push-Reihenfolge
; eines long in Pascal-Konvention keine Rolle spielt.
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

; Wie TiI4FD, nur 1 = vorzeichenlos als letztes
; Argument; derselbe C-Helfer entscheidet daran, ob
; das hoechste Bit als Vorzeichen zaehlt oder nicht.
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

; Jeder Stub steht oben mit public in der Symbol-
; tabelle (siehe Kopf: ohne public waren die eigenen
; Stubs in 1.6 toter Code und Glue nahm watcomc).
SoftStub	ends
