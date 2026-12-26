# Ti84 1.9.2 – Grafikrechner für FreeGEOS

![Ti84 klein](bilder/ti84-klein.png)
![Ti84 Vollbild mit Verlauf und Hilfe](bilder/ti84-vollbild.png)
![Ti84 Graph](bilder/ti84-graph.png)
![Ti84 Infobox mit JME-Logo](bilder/ti84-info.png)

**Neu in 1.9.2 (Johannes' Rückmeldung zu 1.9.1,
26.12.2026):** IZL und Ti84 gehen gut, aber der
Wechsel auf Vollbild war relativ langsam. Ursache im
Resize-Pfad: Jeder Größenwechsel verwarf die alte
Szene, legte eine neue 24-Bit-HugeBitmap an, füllte
zweimal die ganze Fläche (Übergangsbild und
Hintergrund, obwohl Gehäuse und Seitentafeln fast
alles übermalen), malte alle 50 Tasten samt
mindestens 162 Schriftmessungen neu und blitterte
die volle Fläche zweimal (zusätzliches
`MSG_TI_REDRAW` neben der Invalid-Markierung).
Jetzt bleiben beide Szenen (Fenster und Vollbild) in
zwei Cache-Plätzen stehen: Hin- und Zurückschalten
ohne Eingabe dazwischen ist nur noch ein Blit; eine
Zustands-Nummer (`sSceneGen`, jede Eingabe zählt sie
hoch) verhindert, dass eine veraltete Szene
wiederverwendet wird. Gefüllt werden nur noch die
sichtbaren Reste um Übergangsbild, Gehäuse und
Tafeln (`TiTransitionFillRects`/`TiBackgroundRects`
im Kern, host-getestet: Hintergrund 640×480 nur
23.648 statt 307.200 Punkte), die
Tasten-Schriftbreiten stehen in einem kleinen
Breiten-Cache, und das doppelte Neuzeichnen beim
Resize entfällt. Bild und Verhalten sonst gleich,
keine Wurzel-/Trig-Rechnung in Startpfaden.
Version „RAD 1.9.2“ im LCD, „Version 1.9.2“ in der
Infobox. **1.9.2 ersetzt 1.9.1**, ist aber noch
nicht hochgeladen: Johannes testet erst (vor allem
F11 mehrfach hin und zurück, Zeitgefühl), Upload
nur nach seiner Freigabe mit genau den getesteten
Dateien. Details in `ARCHITEKTUR.md`.

**Neu in 1.9.1 (Musterumbau, 26.12.2026):** Der
Rechenkern ist nach dem Notensatz-Rezept (Kritik von
RainerB, Jirka Kunze und Wilfried: Code in `.goc`
statt `.goh`, sprechende Variablennamen) eine eigene
Übersetzungseinheit: Die Implementierung steht in
`Ti84/tlogic.goc` (4.785 Zeilen), `Ti84/tlogic.goh`
ist nur noch die Schnittstelle (Konstanten, Typen,
`extern`-Zustand, Prototypen der 52 Dienste, die das
Hauptmodul ruft; der Rest bleibt `static` im Modul).
Kryptische Zustandsnamen sind sprechend umbenannt,
z. B. `parserText`/`parserPosition`/`parserHasX`
statt `pS`/`pPos`/`pHasX`, `tiParametricExprs`/
`tiPolarExprs`/`tiSequenceExprs` statt `tiPar`/
`tiPol`/`tiSeqF`, `calcError` statt `calcErr`;
lokale `i`/`j`/`x`/`y` bleiben. Verhalten, Token
`TI84`/16506, Ressourcen und Code-Segmente sind
unverändert; keine Wurzel-/Trig-Rechnung in Start-/
Erstbild-Pfaden, eigene Software-Arithmetik wie
bisher. Version „RAD 1.9.1“ im LCD, „Version 1.9.1“
in der Infobox. **1.9.1 ersetzt 1.9**, ist aber noch
nicht hochgeladen: Johannes testet erst, Upload nur
nach seiner Freigabe mit genau den getesteten
Dateien. Details in `ARCHITEKTUR.md`.

**Neu in 1.9 (Johannes' Wunsch, 20.12.2026):** Sein
JME-Logo steht jetzt in der Infobox (Datei-Menü →
„Info über Ti84“), wie in seinen anderen Programmen
(GeoLemminge, GeoDrum). Die Logo-Datei `tlogo.goh`
ist bytegleich von dort übernommen (72 × 72, nur
Schwarz/Dunkelgrau/Weiß); vorher stand dort ein
Rechner-Bild. Copyright-Zeile jetzt „2026 © by
Möllerjaner / Johannes Möller, Syhra“. Sonst keine
Änderung: Rechnung, Übergangsbild und alle
Funktionen wie in 1.8. Version „RAD 1.9“ im LCD,
„Version 1.9“ in der Infobox, ESC schließt sie.
**1.9 ersetzt 1.8** (gleiche Dateigrößen, weil das
Logo gleich groß ist). Noch nicht hochgeladen:
Der Upload ins Repository `freegeos-ti84` erfolgt
erst nach Johannes' Retest und OK mit genau den
getesteten Dateien; dort steht bis dahin die 1.8.

**Neu in 1.8 (Johannes' Rückmeldung zu 1.7,
19.12.2026):** Rechnung auf seinem System bestätigt
(`1+1` = 2, `1234+456` = 1690, maximiert), aber beim
Umschalten auf Vollbild ca. 3 Sekunden schwarzer
Bildschirm. Ursache: Das System löscht die neue
Fensterfläche schwarz, und erst danach baute
`PaintBuffered` die neue Szene im HugeBitmap-Puffer
auf (50 Tasten, Schriften, 24-Bit-Puffer) und
blitterte sie – die ganze Aufbauzeit blieb es schwarz.
Fix: Beim Größenwechsel kommt zuerst die alte Szene
als Übergangsbild mittig auf den Hintergrund (ein
Blit, kein Neuzeichnen, kein Schwarz), dann entsteht
die neue Szene im Puffer und ersetzt das
Übergangsbild am Stück. Dazu werden Schrift- und
Farbwechsel nur noch bei echter Änderung an den
Treiber gegeben (weniger Aufrufe beim Aufbau).
Gemessen in Basebox bei 50.000 Cycles (etwa
Johannes' Tempo): 1.7 zeigte nach F11 in den
Einzelbildern rund 3,5–4 s fast vollständig Schwarz
(88,6 % der Fensterfläche), 1.8 in keinem Bild mehr
(0,2 %, nur Rahmen) – stattdessen steht sofort der
Rechner als Übergangsbild, bis die neue Szene nach
etwa 4–5 s am Stück erscheint; zurück auf
Fenstergröße ebenso ohne Schwarz. Ehrlich: Basebox
ist nicht Johannes' Hardware, die Aufbauzeit selbst
bleibt; sie ist jetzt nur sichtbar überbrückt statt
schwarz. Version „RAD 1.8“ im LCD. **1.8 ersetzt
1.7.** Johannes hat die 1.8 auf seinem System
getestet (klein, maximiert und Vollbild,
`1+1` = 2, `1234+567` = 1801); das kleinere
Übergangsbild auf dunklem Hintergrund stört ihn
nicht. Diese Fassung ist mit genau den von ihm
getesteten Dateien veröffentlicht.

**Neu in 1.7 (Ursache gefunden, Johannes' Diagnose
19.12. 19:52–19:57):** 1.6 lief bei ihm nachweislich,
das About zeigte „FP-Test: 1+1=2 1234+456=1690 OK“,
aber auf dem Home-Bildschirm gaben `1+1`, nur `2` und
`Ans` alle 0. Audit der ausgelieferten Binaries: Die
eigenen double-Stubs in `tsoft.asm` waren **toter
Code** – es fehlten die `public`-Deklarationen, und
Glue linkt die watcomc-Library hartcodiert dazu,
sobald ein Watcom-FP-Extern (`__FDA` & Co.) referenziert
wird (`Tools/glue/pass1ms.c`). 1.6 importierte also
weiter `watcomc` (1253 Stub-Aufrufe dorthin) und
rechnete auf Johannes' System über den alten
Coprozessor-Pfad; der FP-Test mit Konstanten ging
dort zufällig, das Einlesen der Ziffer „1“
(int→double) nicht.

Fix an der Wurzel: Die eigenen Stubs heißen jetzt
`TiFDA`, `TiFDS`, … (public deklariert), und
`tools/rename_stubs.py` benennt die Referenzen im
Compiler-Objekt vor dem Glue-Lauf entsprechend um
(gleiche Länge, OMF-Prüfsummen werden nachgeführt) –
sonst linkt Glue watcomc dazu und meldet doppelte
Symbole. `tools/check_imports.py` prüft vor jeder
Übergabe die Importtabelle: Beide 1.7-Dateien
importieren nur `geos`, `ui`, `ansic`, kein
`watcomc`/`math`. Die Vergleichs-Stubs setzen
zusätzlich die CPU-Flags (`cmp ax,0`), weil der
Compiler `jl`/`jz` nach dem Aufruf auswertet, nicht
nur AX. Dazu nimmt 1.7 die int↔double-Umwandlungen
aus dem Home-Weg: Zahlen werden ganzzahlig eingelesen
(Mantisse als 32-Bit-Ganzzahl, Bitmuster per
`TiDoubleFromU32`, Zehnerpotenz per Mal/Geteilt durch
10), Ganzzahlen ganzzahlig aus dem Bitmuster
angezeigt, Endlichkeit nur aus den Exponent-Bits
gelesen, `CalcSanitize` lässt gültige Werte stehen.
Version unübersehbar: „RAD 1.7“ im LCD-Status,
„Ti84 1.7“ im Leer-Hinweis, Info-Dialog und
MEM-About; die About-Diagnose zeigt FP direkt,
Parser (`1+1`, nur `2`), Home samt `FmtNum(2)`,
Hex-Rohwerte von Parser-/Ans-Ergebnis und Fix/Sci.
**1.7 ersetzt 1.6** (gleicher Paketname
`freegeos-ti84.zip`). Ehrliche Grenze: In Basebox
rechneten alle Versionen korrekt; ob 1.7 auf
Johannes' System jetzt 2 liefert, entscheidet sein
Retest – die Rechnung hängt dort aber erstmals
wirklich nicht mehr am Coprozessor-Pfad.

**Neu in 1.6 (Korrektur der Vorgeschichte, Johannes
19.12. 18:54: „ich habe die 2 noch nie gesehen auch
nicht in der 1.3“):** Der obere Bogen im 1.3-Screenshot
war nicht die abgeschnittene 2, sondern die
abgeschnittene 0. Ti84 hat auf Johannes' System also
nie richtig gerechnet: 1.2 gab immer falsches
ERR:OVERFLOW, 1.3 bis 1.5 gaben `1+1` = 0 (ab 1.4 mit
vollständigen Ziffern). Die 1.5-Theorie (GrFontMetrics
stört den FP-Zustand) ist damit widerlegt bzw. nicht
die Ursache.

Ursache-Klasse: Jeder C-`double`-Operator wird vom
Watcom-Compiler in einen Stub-Aufruf übersetzt
(`__FDA`, `__FDS`, …). Diese Stubs stehen normalerweise
in der watcomc-Library und legen die Operanden auf den
Float-Stapel der Math-Library – damit hängt jede
Rechnung am Coprozessor-Pfad des Zielsystems
(`[math] coprocessor=`, Hardware-Erkennung, INTX87).
In Basebox stimmt dieser Weg, auf Johannes' System
liefert er 0.

Fix an der Wurzel: 1.6 bringt die Stubs selbst mit
(`Ti84/tsoft.asm`) und rechnet `double` in eigener,
rein ganzzahliger Software nach IEEE 754
(`Ti84/tsoft.goh`, bitgenau, Rundung zum nächsten
geraden Wert). Kein Coprozessor, kein Float-Stapel,
keine Math-/watcomc-Library im Rechenweg; die `.gp`
importiert sie nicht mehr. Die vollständigen Ziffern
aus 1.4/1.5 (Integer-Zeilenhöhe) bleiben. Diagnose:
2nd + Plus-Taste (MEM) → „1:About Ti84“ zeigt
„FP-Test: 1+1=2 1234+456=1690 OK“. **1.6 ersetzt 1.5**
(gleicher Paketname `freegeos-ti84.zip`).

**Neu in 1.5 (Johannes' Fehler aus 1.4, 19.12.: Die
Ergebnisziffern waren jetzt vollständig sichtbar, aber
zweimal `1+1` ergab zweimal 0 statt 2 – 1.4 hatte die
Rechnung auf seinem System kaputt gemacht, in Basebox
stimmte sie):** Einzige neue API in 1.4 war
`GrFontMetrics`. Beim Zeichnen wurden viele
Schriftgrößen/-stile vermessen, die sonst nie gezeichnet
werden; das lässt den Font-Treiber dafür Schriften
erzeugen und kann auf Johannes' Coprozessor-/Math-
Library-Pfad den FP-Zustand stören – dieselbe Klasse
wie das manuelle FloatInit bis 1.2 (falsches
ERR:OVERFLOW). In der Kernel-Quelle liest
`GrFontMetrics` selbst nur Felder der gelockten Schrift
(`graphicsTextMetrics.asm`), aber das Locken erzeugt die
Schrift über den Treiber; der Bitstream-Treiber legt
dafür sogar selbst einen Float-Stapel an
(`FloatInit`/`FloatExit` in `mainManager.asm`).

Fix an der Wurzel: 1.5 misst gar nichts mehr. Die
Zeilenhöhe ist eine reine Integer-Obergrenze aus der
Nenngröße (`TiFontBoxBound`: anderthalb mal Nenngröße
plus Reserve, Zeile plus 5 Punkte Trennung) – groß
genug, dass Bison fett auch auf Johannes' System
vollständig in die Zeile passt; passen keine sechs
Zeilen ins LCD, wird die nächstkleinere Nenngröße
gewählt statt abzuschneiden. Kein neuer API-Pfad, keine
Schrift-Erzeugung außerhalb des eigentlichen Zeichnens,
keine Gleitkomma-Berührung in der Layoutrechnung; der
Zeichenweg benutzt wieder nur die Schriften/Größen wie
in 1.3, wo `1+1` noch 2 ergab. Schwarz-Fix (nur
geänderte Ausschnitte), Systemschriften und Layout
unverändert. **1.5 ersetzt 1.4** (gleicher Paketname
`freegeos-ti84.zip`).

**Neu in 1.4 (Johannes' Fehler aus 1.3, 19.12.: kein
ERR:OVERFLOW mehr, aber bei `1+1` war vom Ergebnis nur
der obere Bogen der 2 sichtbar):** Die Zeilenhöhe
(`lcdFont + 3`) war für Bison fett auf seinem System zu
klein, die untere Ziffernhälfte wurde vom Eingabe-
Streifen übermalt. Die größere Zeilenhöhe bleibt in
1.5, nur als Integer-Obergrenze statt Messung (oben).

**Neu in 1.3 (Johannes' Fehler aus 1.2: „es kommt immer
error Overflow“ – selbst 1+1 gab ERR:OVERFLOW statt 2):**
Der Fehler war in Basebox und Host-Tests nicht
reproduzierbar (dort immer 1690), also wurde die ganze
Overflow-/Endlichkeits-Kette so umgebaut, dass sie auf
keiner Hardware falsch auslösen kann:

1. **Kein manuelles FloatInit/FloatExit mehr.** Die
   Math-Bibliothek legt den FP-Stapel automatisch für
   jeden Thread an (`library math`), inklusive
   Hardware-Init, wenn das System einen Coprozessor
   erkennt oder `[math] coprocessor=` in der GEOS.INI
   steht. Bis 1.2 legte Ti84 einen zweiten eigenen
   Stapel darüber und nahm ihn beim Schließen wieder
   weg – ohne dass die Hardware-Buchführung (FPU-Zustand
   und Stapel-Tiefe pro Thread) davon erfuhr. Auf einem
   System mit Coprozessor-Pfad kann das den FP-Stapel
   verschieben: Die Addition läuft, aber der folgende
   Vergleich sieht einen falschen Operanden und meldet
   „nicht endlich“. Basebox rechnet in reiner Emulation
   und sah den Fehler deshalb nie. Die Watcom-Float-
   Test-App und FP2Asc rechnen mit `double` ganz ohne
   manuelles FloatInit; so jetzt auch Ti84.
2. **Endlichkeitsprüfung ohne große Konstante und ohne
   Bitmuster.** `dfinite` war `x==x && |x|<1e308`. Auf
   GEOS ist NaN über denselben Exponenten kodiert wie
   Unendlich, `x==x` ist dort kein verlässlicher
   NaN-Test. Jetzt: `x==0` ist endlich, sonst muss
   `x/x` genau 1 sein (für Unendlich/NaN ist `x/x`
   NaN). Keine 1e308-Konstante mehr im Vergleich.
3. **Echte TI-Überlaufgrenze.** `ERR:OVERFLOW` gibt es
   nur noch, wenn das Ergebnis betragsmäßig über
   9.999999999E99 liegt oder nicht endlich ist
   (Exponent/Mantisse durch Teilen/Multiplizieren mit
   10 bestimmt, schleifenbegrenzt). 1690 (Exponent 3)
   kann dort nie landen; `9E99*9` und `1E100` bleiben
   echte Überläufe. Die Prüfung wurde nicht
   abgeschaltet, sie ist jetzt korrekt und portabel.
4. **Deterministische Initialisierung.** Alle
   `Val`-Listenfelder, Ans, Variablen und
   Statistik-/Regressionswerte werden vollständig
   genullt; kaputte Modus-/Fenster-/Listenwerte aus
   INI oder altem Zustand werden vor jeder Auswertung
   saniert (`CalcSanitize`), gültige Werte bleiben.
   Formatieren setzt den globalen Fehlercode nicht
   mehr, und die Fehlerbox zeigt einen Schnappschuss
   des Fehlercodes statt des veränderlichen Globals.
5. **Fix-Formatierung korrigiert:** 1690 mit Fix 2 ist
   jetzt `1690.00` (vorher `1690`), 0.5 mit Fix 2 ist
   `0.50`. Sci/Eng von 1690: `1.69E3`.

Schwarz-Fix (1.1), ENTER-/Y-Editor-Fixes (1.2), Layout
und Systemschriften unverändert.

**Neu in 1.2 (Johannes' zwei Fehler aus 1.1):**

1. **ENTER ohne Wirkung auf dem Home-Screen.** Das Startfenster
   war mit 380×560 höher als der sichtbare Bereich eines
   600 Punkte hohen Schirms (Titel, Menü und Taskleiste kommen
   dazu): Die untersten Tastenreihen (STO>/1/2/3/+ und
   ON/0/./(-)/ENTER) wurden über den Fensterrand gemalt, lagen
   aber außerhalb der mausempfangenden Ansicht – Maus-Klicks
   auf ENTER kamen nie an. Startgröße jetzt 350×510,
   Mindestgröße 280×420, und die Zeichenfläche wächst nie
   über die Ansicht hinaus. Dazu schluckten ALPHA/A-LOCK das
   ENTER still (ENTER hat keine ALPHA-Belegung), ein hängender
   2nd-Schalter machte es zu ENTRY, und Tippen auf der
   Computer-Tastatur ließ diese Schalter für das folgende
   ENTER stehen. Jetzt gilt: ENTER wertet immer aus oder
   zeigt einen Fehler – per Maus und per Computer-Tastatur,
   auch unter ALPHA/A-LOCK/2nd, nach Y=-Editor und nach
   Fehler/Quit. 2ND/ALPHA steht sichtbar im Display.
2. **Absturz KR-07 im Y=-Editor** (`Y1=sin(2`, `Y2=cos(8`).
   Die reine Szene stürzte in Basebox mit 1.1 nicht ab, aber
   das Audit fand mehrere Absturzpfade derselben Klasse:
   A-LOCK plus Graph-Reihe rekursierte endlos
   (PressKey→AlphaKey→PressKey), Y-Selbstbezüge (`Y1=Y1`)
   ebenso, Funktionen ohne Argumente (`sin()`) lasen
   uninitialisierte Werte, die Parser-Tiefengrenze (60) war
   für den UI-Stapel viel zu hoch, nicht-endliche Werte
   konnten Endlosschleifen auslösen, und datentragende
   Code-Segmente waren bis auf eines verwerfbar
   (discardable). Alles gehärtet: Unvollständige oder
   fehlerhafte Y-Funktionen melden beim Wechsel zu
   GRAPH/TABLE/TRACE `ERR:SYNTAX` mit 1:Quit / 2:Goto zurück
   in den Editor, statt abzustürzen oder eine leere Achse zu
   zeigen; Definitionslücken (`1/X`, `sqrt(X)`) blockieren
   den Graphen nicht. UI-Thread-Stapel +16000 Byte,
   Rekursionsgrenzen im Kern, alle Code-Ressourcen
   `no-discard`. Außerdem las 1.1 die Y1–Y3-Werte nie aus
   der GEOS.INI zurück (Puffergröße 0 übergeben) – behoben.
   Der Schwarz-Fix aus 1.1 (nur geänderte Ausschnitte)
   bleibt unverändert.

**Neu in 1.1 (Schwarz-Fehler behoben):** In 1.0 wurde bei jeder
Eingabe erst alles schwarz und der Rechner baute sich langsam
wieder auf, weil jede Eingabe den Bild-Cache verwarf, die ganze
Szene (Gehäuse, 50 Tasten, Verlauf/Hilfe) neu malte und das volle
Fenster blitterte. Ab 1.1 bleibt die ruhende Szene im
HugeBitmap-Cache stehen (Muster wie GeoDrum 1.1); eine Eingabe
malt nur den geänderten Ausschnitt in den Cache und blittert nur
diesen Ausschnitt: Tippen nur die Eingabezeile (ca. 1–3 % der
Fensterfläche), 2nd/ALPHA nur Statuszeile und die eine Taste,
Maus-Druck nur die gedrückte Taste, Menü/Y=/GRAPH nur das Display
(ca. 12–23 %), ENTER zusätzlich die Verlaufstafel, TRACE nur das
Fadenkreuz als Überlagerung (alte Position aus dem Cache, keine
Kurve wird neu ausgewertet). Voll neu gemalt wird nur bei Start,
Größenänderung und Farbwechsel. Funktionen, Layout und
Systemschriften sind unverändert.

Ti84 ist ein Grafikrechner im möglichst originalen TI-84-Tastenlayout
für FreeGEOS: dunkles Gehäuse, helles LCD, darunter die vollständige
Tastatur mit blauer 2nd- und grüner ALPHA-Beschriftung über jeder
Taste. Das Fenster startet in sinnvoller Größe und skaliert
proportional bis maximiert/Vollbild (F11); bei breitem Fenster
erscheinen links eine Verlaufstafel und rechts eine Hilfetafel,
ohne dass das Gehäuse verzerrt wird. Mindestgröße 280×420, Startgröße 350×510.

**Nicht mit Texas Instruments verbunden.** Ti84 ist ein
unabhängiges Hobby-Projekt; Layout und Tastenbeschriftung sind dem
Vorbild nachempfunden.

## Installation

Eine der beiden Dateien aus `fertig/` in den Ordner `WORLD`
kopieren (nicht beide gleichzeitig, gleiches Token):

| Datei | Größe | Fassung |
|---|---|---|
| `ti84.geo` | 165.386 Byte | normal / 16 Farben |
| `ti84ec.geo` | 230.370 Byte | Echtfarben (EC) |

Danach erscheint „Ti84“ (EC-Fassung: „EC Ti84“) in WORLD.
Zeigt GeoManager noch ein altes Symbol, alte Geode entfernen,
Ordner aktualisieren bzw. GEOS neu starten (Token-Datenbank).

Einstellungen (Winkelmodus, Fix, Farben, Y1–Y3) stehen in der
GEOS.INI im Abschnitt `[Ti84]` und werden beim Schließen
gespeichert. Das Dach `^` wird dort als `~` abgelegt.

## Systemschriften

Auf Johannes' Wunsch möglichst alle Texte in PC/GEOS-
Systemschriften, eingefärbt wie im TI-84-Layout:

- **Berkeley**: Displaytext/Eingabe, Tasten-Hauptbeschriftung
  (außer Zahlen)
- **Bison**: Zahlen, Ergebnisse, Tabellenwerte, Zahlentasten
- **Esquire**: 2nd-/ALPHA-Beschriftungen, Menüs, Displaytitel,
  Status (RAD/DEG), „GRAPHING CALCULATOR“
- **University**: Gehäuse-Schriftzug „Ti84“ und
  Seitentafel-Überschriften (Verlauf/Hilfe)
- Info-Dialog: normale FreeGEOS-UI-Schrift des Systems

Keine selbstgezeichnete Schrift für Text. Ausnahmen nur bei
Symbolen: Die Pfeile des Pfeilkreuzes sind Dreiecke; θ, √ und π
werden als `th`, `sqrt` und `pi` in Systemschrift dargestellt,
STO> als Text, die Zuweisung in der Eingabe als `->`.
Schriftgrößen wachsen mit der Fenstergröße.

## Bedienung

Tasten per Maus anklicken (mit Druck-Feedback) oder
Computer-Tastatur parallel benutzen:

- Ziffern, `+ - * / ^ ( ) . ,`, Enter, Backspace (DEL),
  Escape (zurück/CLEAR), Pfeile (Cursor/TRACE/Menüs)
- F1–F5 = Y=, WINDOW, ZOOM, TRACE, GRAPH
- F11 = Vollbild ein/aus
- Strg+Z / Strg+Y = Undo/Redo der Home-Eingabe
- Buchstaben = Variablen/Funktionstext; im CATALOG filtert
  Tippen die Funktionsliste
- Ansicht-Menü: Vollbild, 16 Farben, Echtfarben (RGB)

2nd-Belegung (wie Original), u. a.: STAT PLOT, TBLSET, FORMAT,
CALC, TABLE, QUIT, INS, A-LOCK, LINK, LIST, TEST, ANGLE, DRAW,
DISTR, MATRIX, SIN^-1/COS^-1/TAN^-1, pi, sqrt, EE, { }, e,
10^, e^, u/v/w, [ ], L4/L5/L6, RCL, L1/L2/L3, MEM, OFF,
CATALOG, i, ANS, ENTRY. ALPHA: A–Z, θ als `th`, F1–F5 auf der
Graph-Reihe, X/Y/Z auf STO>/1/2.

## Funktionen

- **Home**: Ausdruckseingabe mit Cursor, Verlauf, ENTRY, Ans,
  Undo/Redo, Fehleranzeige `ERR:SYNTAX`, `ERR:DIVIDE BY 0`,
  `ERR:DOMAIN`, `ERR:OVERFLOW`, `ERR:DIMENSION`,
  `ERR:UNDEFINED`, `ERR:MEMORY`, `ERR:DATA TYPE` mit
  1:Quit / 2:Goto. Implizite Multiplikation (`2pi`, `3(4+1)`,
  `2X`), Potenzen (rechtsassoziativ, `-2^2=-4`), Wurzeln,
  Fakultät/Gamma, Prozent, EE-Schreibweise, `>Frac`, `>Dec`,
  `>Rect`, `>Polar`, `>DMS`, Vergleiche und Logik
  (`and/or/xor/not`), komplexe Zahlen (Real, a+bi,
  re^(itheta)), Variablen A–Z + Theta, STO> (`->`).
- **Parser/Funktionen**: sin/cos/tan und Umkehrungen,
  sinh/cosh/tanh und Umkehrungen, log/ln/logBASE, 10^, e^,
  sqrt/cbrt, abs/int/iPart/fPart/round/min/max/lcm/gcd,
  nPr/nCr, rand/randInt/randNorm/randBin, pi, e, i.
  DEG/RAD, Normal/Sci/Eng, Float/Fix 0–9.
- **Graph**: Y1–Y9/Y0 mit An/Aus, WINDOW
  (Xmin/Xmax/Xscl/Ymin/Ymax/Yscl/Xres), ZOOM (ZBox, In/Out,
  ZDecimal, ZSquare, ZStandard, ZTrig, ZInteger, ZoomStat,
  ZFrac), TRACE mit X/Y-Anzeige, freier Cursor, CALC (value,
  zero, minimum, maximum, intersect, dy/dx, Integral),
  TABLE mit TblStart/DeltaTbl und TBLSET, FORMAT
  (Gitter/Achsen/Labels/Koordinaten).
- **MODE**: Normal/Sci/Eng, Float/Fix, Radian/Degree,
  Func/Par/Pol/Seq, Connected/Dot, Sequential/Simul,
  Real/a+bi/re^itheta, Full/Horiz/G-T.
- **Menüs**: MATH (inkl. NUM, CPX, PRB), TEST, ANGLE, DRAW,
  DISTR (normal/t/chi2/binomial/poisson, invNorm), LIST,
  MATRIX [A]–[E] (Editor, det, rref/ref, Inverse,
  Transponierte, Grundrechen), VARS, RCL, CATALOG mit Suche,
  MEM (About/Check RAM/Clear Entries/Reset), LINK (Info).
- **STAT**: Listen-Editor L1–L6, 1-Var/2-Var Stats,
  LinReg/QuadReg/ExpReg/PwrReg/LnReg, SortA/SortD, ClrList,
  STAT PLOT (Scatter, XYLine, Histogram, Boxplot).
- **APPS**: Finanzrechner TVM (N, I%, PV, PMT, FV),
  Einheitenumrechnung, Periodensystem (118 Elemente),
  Katalog, Info.
- **PRGM**: 3 Programme à 24 Zeilen, Editor und Ausführen
  einer TI-Basic-Teilmenge (siehe Einschränkungen).
- **ON/OFF**: 2nd+ON dunkelt das LCD, beliebige Taste weckt.
  QUIT (2nd+MODE) geht zurück auf Home.

Startdaten: `Y1=X^2-4`, `L1={1,2,3,4,5}`,
`L2={2,4,5,4,6}`, `[A]=[[1,2],[3,4]]`, TVM-Beispiel,
PROG1-Beispiel (`Disp "HALLO"`, For-Schleife, `Disp I^2`).

## Ehrliche Einschränkungen

- Listen in Ausdrücken höchstens **12 Werte** (Val liegt auf
  dem UI-Thread-Stapel); Statistiklisten L1–L6 fassen 64.
  `seq(...)` in Ausdrücken daher höchstens 12 Werte.
- Matrizen: 5 Stück [A]–[E], höchstens 6×6; die Dimensionen
  lassen sich im Editor nicht ändern ([A] startet als 2×2).
- Par/Pol/Seq sind Teilumsetzungen: X1T/Y1T–X3T/Y3T, r1–r3,
  u(n)/v(n) gehen, aber ohne vollständige T/Theta/n-
  Fenstereditoren wie im Original.
- TABLE: Ask ist nur eine Einstellung; das einzelne
  X-Abfragen wie im Original ist nicht vollständig umgesetzt.
- DRAW erzeugt feste Standardobjekte statt Parameterabfrage
  wie im Original.
- Sequential/Simul wird gespeichert; die Zeichenreihenfolge
  wird nicht originalgetreu simuliert (Endbild gleich).
- LINK überträgt nichts (nur Info „Kein Kabel“).
- ZTest/TTest sind Funktionen auf L1; der p-Wert steht nur
  intern in `regR`, angezeigt wird primär z/t.
- TVM vereinfacht: P/Y=C/Y=1, I% ist der Zins je Periode
  (Startbeispiel 0,5 = 6 % im Jahr bei Monatsperioden).
- PRGM/TI-Basic ist eine Teilmenge: Disp, Zuweisung,
  If/Then/Else/End, For, While, Repeat, Lbl/Goto, Return,
  Stop, Pause, ClrHome, Ausdruck allein; Input/Prompt zeigen
  nur den vorhandenen Variablenwert und warten nicht auf
  Eingabe. Schrittgrenze 20000 gegen Endlosschleifen.
- `Xres` wird angezeigt/geparst, die Abtastung ist praktisch
  pixelbezogen.
- Keine echte Hilfe-Datei; die Hilfetafel im breiten Fenster
  fasst die wichtigsten Tasten zusammen.

## Bauen

Quellcode in `Ti84/` (`ti84.goc` Oberfläche/Bedienung,
`tlogic.goc` Rechenkern, `tlogic.goh` Schnittstelle, `tsoft.goh`/`tsoft.asm`
eigene double-Arithmetik, `ti84.gp`). Bauen mit
pcgeos/OpenWatcom über das Skript (Pfade ggf. per
`PCGEOS=`/`WATCOM=` anpassen):

```sh
sh tools/build.sh
```

Das Skript kopiert die Quellen nach
`Local/Appl/Ti84`, erzeugt das Makefile mit `mkmf`
neu (seit 1.9.1 zwei `.goc`-Module), baut die
Objekte, benennt die Stub-Referenzen in beiden
Objekten um (`tools/rename_stubs.py`, siehe
1.7 oben – ohne diesen Schritt linkt Glue hartcodiert
`watcomc` dazu und die eigene Arithmetik läuft nicht),
linkt beide Fassungen nach `fertig/` und prüft die
Importtabelle (`tools/check_imports.py`: kein
`watcomc`/`math`-Direktimport).

Wichtig: **keine** `library math`/`library watcomc`
in der `.gp`, kein manuelles FloatInit, und ein größerer
UI-Thread-Stapel
(`MSG_PROCESS_CREATE_UI_THREAD`, +16000 Byte) – der rekursive
Parser sprengt sonst die Vorgabe von 2000 Byte (KR-06/KR-07).
Funktionszeiger auf Funktionen in anderen Code-Ressourcen
werden nicht benutzt (Relokation), stattdessen Dispatch über
die Funktionsnummer.

## Tests

Host-Prüfstand (derselbe Rechenkern wie in der App):

```sh
cd test
gcc -Wall -Wextra -o harness main.c -lm
./harness
# 70575 Pruefungen, 0 Fehler
```

Geprüft u. a. Vorrang/Klammern/Potenz, implizite
Multiplikation, Trigonometrie DEG/RAD gegen libm,
exp/ln/log/Wurzeln, Hyperbelfunktionen, Kombinatorik,
komplexe Zahlen, Listen/seq, Statistik/Regression, Matrizen,
Verteilungen gegen Tabellenwerte, Graph-CALC
(zero/min/max/intersect/Integral), TVM, Einheiten,
Periodensystem, TI-Basic-Teilmenge, Tastenlayout (50 Tasten)
und Geometrie bei mehreren Fenstergrößen.

Basebox-Laufzeittest 1.9.2 (640×480, 50.000
Cycles, Screenshots `shots192/`): NC Start
„RAD 1.9.2“, `1+1` = 2.00 per Maus-Tasten, F11
mehrfach hin und zurück (Szene stabil: klein→voll
0,45–0,52 s, voll→klein nach dem ersten Wechsel
0,45 s; vorher 1.9.1 voll→klein 1,81–2,10 s, wobei
das System den Desktop dahinter noch nachmalt),
in Vollbild getippte „7“ steht nach dem
Zurückschalten auch im kleinen Fenster (keine
veraltete Szene), GRAPH-Parabel klein und voll,
Info „Version 1.9.2“ mit JME-Logo und ESC, Ti84
beenden und GEOS bis zum DOS-Prompt verlassen.
EC ebenso: Start, `1+1` = 2.00, F11 hin und
zurück. Host-Prüfstand: 70.575 Prüfungen, 0 Fehler.
Ehrlich: Basebox ist schneller als Johannes'
System, die Zeiten sind nur Vorher/Nachher im
selben Ablauf; der „GEOS.INI damaged“-Dialog beim
Beenden ist Altbestand der Testumgebung (auch mit
1.9/1.9.1), keine 1.9.2-Regression.

Basebox-Laufzeittest 1.9.1 (640×480, Screenshots
`shots191/`): NC Start „RAD 1.9.1“, `1+1` = 2.00 per
Maus-Tasten + Tastatur-ENTER, Y=-Editor
(`Y1=X^2-4`) und GRAPH-Parabel, 2nd-/ALPHA-Ring,
Vollbild (Ansicht-Menü) und zurück per F11,
Minimieren/Wiederherstellen mit intaktem Graphen,
Info „Version 1.9.1“ mit JME-Logo und ESC, Ti84
beenden und GEOS bis zum DOS-Prompt verlassen.
EC-Fassung ebenso: Start, `1+1` = 2.00, GRAPH,
beenden. Host-Prüfstand: 70.568 Prüfungen, 0 Fehler
(gleiche Zahl wie 1.9). Ehrlich: nur Basebox, kein
Test auf Johannes' Hardware; der „GEOS.INI damaged“-
Dialog beim Beenden tritt in dieser Testumgebung
auch mit der Original-1.9 auf (Altbestand der
Test-INI, keine 1.9.1-Regression).

Basebox-Laufzeittest mit den exakten 1.7-Dateien
(Vorschaubilder in `bilder/` aus echten Screenshots,
`shots17/`), Ergebnisbereich jeweils angesehen:
EC-Fassung kleines Fenster, alte INI (Fix 2,
`Y1=sin(2`, `Y2=cos(8`), „RAD 1.7“ im LCD:
MEM-About-Diagnose vollständig richtig (FP OK,
Parser/Home 2.00, Hex `4000000000000000`), Home
`2` = 2.00, `Ans` = 2.00, `1+1` = 2.00 per Maus,
`1234+456` = 1690.00 per Tastatur-ENTER,
Y=-Editor `sin(2`/`cos(8` GRAPH = `ERR:SYNTAX` mit
1:Quit/2:Goto (kein KR), korrigiert `sin(2X)`/
`cos(8X)` Graph und TRACE (`Y1 X=0.00 Y=0.00`),
Vollbild (F11) mit Verlauf-/Hilfetafel, Info-Dialog
„Version 1.7“. Normale 16-Farben-Fassung: zweimal
`1+1` = 2.00 (Maus- und Tastatur-ENTER), Icon in
WORLD. Host-Tests: 70.568 Prüfungen, 0 Fehler,
darunter die Soft-Float-Arithmetik bitgenau gegen
native Arithmetik (feste Werte und 20.000 Zufalls-
Bitmuster) und die 1.7-Home-Regressionen
(ganzzahliges Einlesen/Anzeigen, Hex, Sanitize).
Ehrliche Grenze: In Basebox rechneten alle Versionen
korrekt – ob 1.7 auf Johannes' System jetzt 2
liefert, entscheidet allein sein Retest. Erstmals
läuft dort aber nachweislich die eigene Arithmetik
(Importtabelle ohne `watcomc`).

Bekannter Umgebungs-Quirk: Basebox stellt Rot und Blau
vertauscht dar (2nd-Taste erscheint orange/rot statt blau,
2nd-Beschriftung orange/gelb). Farb-Indizes und RGB-Werte im
Code sind korrekt; GeoDrum zeigt in Basebox denselben Tausch.
Bitte auf echter Hardware gegenprüfen – die Kanäle wurden
bewusst nicht im Code getauscht.

Nur Johannes kann auf seinem System bestätigen:
Flüssigkeit beim Skalieren/Zeichnen, echte Farben
(2nd blau, ALPHA grün), Tastaturverhalten und Lesbarkeit
der kleinen 2nd-/ALPHA-Beschriftungen auf seiner Hardware.

Version 1.8 wurde mit genau den Dateien veröffentlicht,
die Johannes auf seinem System getestet hat. Version 1.9
(JME-Logo in der Infobox) ist noch nicht hochgeladen und
folgt nach seinem Retest und OK.
