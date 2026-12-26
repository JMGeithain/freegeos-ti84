# Ti84 1.9.2 – Architektur (26. Dezember 2026)

> **Stand:** Version 1.9.2 (Vollbild-Wechsel
> beschleunigt: zwei Szenen-Cache-Plätze mit
> Zustands-Nummer, nur sichtbare Füllreste,
> Tasten-Breitencache, kein doppeltes Resize-
> Neuzeichnen; Verhalten sonst unverändert). In
> Basebox geprüft; Johannes' Retest auf seinem
> System steht aus, nichts hochgeladen.

## Module

- `Ti84/ti84.goc` – Hauptprogramm: Oberfläche,
  Menüs, Eingabe, Zeichnen (HugeBitmap-Cache),
  **alle `@method`-Einträge** (GProcessClass,
  GContentClass, GTiClass). Bindet vom Rechenkern
  nur die Schnittstelle `tlogic.goh` ein.
- `Ti84/tlogic.goc` – Rechenkern als eigene
  Übersetzungseinheit (4.785 Zeilen, 160 Funktionen):
  eigene Mathematik, Ausdrucks-Parser mit impliziter
  Multiplikation, komplexe Zahlen und Listen,
  Statistik/Regression, Matrizen, Verteilungen,
  Graphen-CALC, TVM, Einheiten, Periodensystem,
  TI-Basic-Teilmenge, Tasten-/Layout-Geometrie und
  die Dirty-Ausschnitt-Rechnung fürs flackerfreie
  Zeichnen. Keine Methoden, keine Objekte – darum
  keine ClassStruct-Kopien (Notensatz-Lehre).
- `Ti84/tlogic.goh` – nur Schnittstelle (239 Zeilen):
  Konstanten/Fehlercodes, Typen (`Cx`, `Val`, `Unit`,
  `TiKey`, `TiCacheState`, `TiRect`), Tasten-
  Kennungen `K_...`, `extern`-Zustand und Prototypen
  der 52 Dienste, die das Hauptmodul ruft. Exportiert
  ist nur, was `ti84.goc` wirklich benutzt; die
  übrigen rund 100 Funktionen und der Parser-Zustand
  (`parserText`, `parserPosition`, `parserHasX`, …)
  bleiben `static` im Modul.
- `Ti84/tsoft.goh` / `tsoft.asm` – eigene
  Software-`double`-Arithmetik (IEEE 754, ganzzahlig),
  unverändert. Kein `watcomc`/`math`-Import, keine
  Wurzel-/Trig-Rechnung in Start-/Erstbild-Pfaden
  (Johannes' Coprozessor-Pfad, 1+1 = 0 in 1.6).
- `Ti84/ticon.goh`, `tlogo.goh` – Icon und
  JME-Logo (Daten, bleiben Daten).
- `Ti84/ti84.gp` – Token `TI84`/16506 und alle
  Code-Ressourcen unverändert (`CalcCode` …
  `CalcCode8`, `DrawCode` … `DrawCode4`, `SoftCode`,
  `SoftStub`, alle `no-discard`). Nur eine Fassung
  (NC `ti84.geo` oder EC `ti84ec.geo`, gleicher
  Token) darf in `WORLD` liegen.

## Schneller Vollbild-Wechsel 1.9.2

Ursache (Codepfad F11/Resize bis 1.9.1): `NewSize`
invalidierte den Cache und markierte Geometrie/Bild
ungültig, `MSG_META_CONTENT_VIEW_SIZE_CHANGED`
schickte zusätzlich `MSG_TI_REDRAW` mit
Vollflächen-`GrInvalRect` – zwei `MSG_VIS_DRAW`,
zwei Vollbild-Blits je Wechsel. `PaintBuffered`
füllte fürs Übergangsbild die ganze Fläche, warf
die alte HugeBitmap weg, legte eine neue
24-Bit-Bitmap an, `PaintAll` füllte erneut die
ganze Fläche (plus Verlaufstafel-Rechteck), malte
Gehäuse, Tafeln, Display und 50 Tasten mit
mindestens 162 `GrTextWidth`-Messungen (Passprobe,
Schrumpf-Schleife, Zentrierung) und blitterte voll.

Fix, Bild pixelgleich gedacht:

1. Zwei Cache-Plätze (`TiSceneSlot sSlots[2]`,
   Fenster- und Vollbild-Szene) mit Größe,
   Farbtiefe, Cache-Zustand und Zustands-Nummer
   `sSceneGen`. Jede Eingabe (`RedrawChange`) zählt
   die Nummer hoch, `SnapshotCache` stempelt die
   aktuelle Szene. Wiederverwendet wird nur bei
   gleicher Nummer, Größe und Farbtiefe – sonst
   Übergangsbild plus Neuaufbau in den anderen
   Platz, dessen Bitmap bei gleicher Größe
   wiederverwendet statt neu angelegt wird. Kein
   Speicher für den zweiten Platz: nach dem
   Übergangsbild alte Szene opfern, sonst direkt
   zeichnen wie in 1.0. `sBuf*` bleibt Spiegel des
   aktuellen Platzes (`StoreSlot`/`LoadSlot`),
   `RefreshLcdGeom` leitet die Display-Geometrie
   nach dem Wechsel neu ab (Integer, keine
   Schriftmessung).
2. Nur sichtbare Füllreste: `TiTransitionFillRects`
   (Streifen um die alte Szene) und
   `TiBackgroundRects` (Komplement der
   Gehäuse-/Tafel-Kreuze, Eckenquadrate der
   Rundungen bleiben Füllfläche) im Kern,
   host-getestet (Fläche, Überlappung, Ecken/Mitten,
   Rückfall -1 = Vollfüllung). Verlaufstafel füllt
   nur noch ihre vier Eckenquadrate.
3. Tasten-Breitencache `KeyLabelWidth`
   (Haupt 9..18, Zweit 9..12 je Taste): einmal
   gemessen, danach keine `GrTextWidth` und keine
   Schriftwechsel in der Schrumpf-Schleife mehr.
4. `MSG_TI_REDRAW` entfernt: Die Invalid-Markierung
   in `NewSize` löst das Neuzeichnen bereits aus
   (in Basebox verifiziert, F11 malt vollständig).

## Musterumbau 1.9.1 (Rezept-Anwendung)

1. Klassen/Objekte bleiben im Hauptmodul; der Kern
   hat keine Klassen, also keine Deklarations-`.goh`
   nötig.
2. Gemeinsamer Zustand: Definitionen **einmal** in
   `tlogic.goc` (dort gehört er hin, nur ein
   Verbraucher), Deklarationen `extern` in
   `tlogic.goh`. Modulprivates bleibt `static`
   (Parser-Zustand, `tiTStep`, Statistik-Puffer,
   Funktions-Tabelle, Einheiten-/Element-Tabellen
   bis auf die exportierten Zeiger-Tabellen).
3. `tlogic.goc` hat einen Modul-Prolog: `geos.h` nur
   unter `__GEOS__` (Basistypen `word`/`sword`/
   `sdword`/`byte`), `string.h` und `tlogic.goh`.
   So kann der Host-Prüfstand (`test/main.c`) die
   Datei als eine Übersetzungseinheit einbinden und
   weiter auch die `static`-Interna prüfen.
4. Methoden nur im Hauptmodul (siehe oben).
5. Kryptische Namen sprechend umbenannt
   (Wortgrenzen, in Kern, Hauptmodul und Prüfstand):
   `pS`→`parserText`, `pPos`→`parserPosition`,
   `pHasX`→`parserHasX`, `pXVal`→`parserXValue`,
   `pDepth`→`parserDepth`, `tiPar`→
   `tiParametricExprs`, `tiPol`→`tiPolarExprs`,
   `tiSeqF`→`tiSequenceExprs`, `calcErr`→`calcError`,
   `tiVar`→`tiVariables`, `tiAns`→`tiAnswer`,
   `tiDeg`→`tiDegreeMode`, `tiY`→`tiYFunctions`,
   `tiMat`→`tiMatrices`, `tiList`→`tiLists`,
   `tiTblAsk`→`tiTableAsk`, `tiTvm`→`tiTvmValues`,
   `prgmOut`→`programOutput`, `elemSym`→
   `elementSymbols` u. a. Lokale `i`/`j`/`x`/`y` und
   Formel-Kurzformen bleiben, Strukturfelder
   (`re`/`im`, `kind`/`row`/`col`) unverändert.
   Kommentare sind erhalten und mit umbenannt.
6. Bauen: `tools/build.sh` kopiert beide Module,
   erzeugt das Makefile mit `mkmf` neu, baut
   `ti84.obj` + `tlogic.obj` + `tsoft.obj` (NC und
   EC), benennt die Watcom-Stub-Referenzen in
   **beiden** Objekten um (`rename_stubs.py`, die
   `double`-Operationen stehen jetzt vor allem in
   `tlogic.obj`) und prüft die Importtabelle
   (`check_imports.py`: nur `geos`/`ui`/`ansic`).

### Lehre aus dem Umbau

Segmentübergreifend gerufene Funktionen dürfen nicht
`static` sein, sonst meldet der Glue-Linker sie als
`undefined` (Notensatz-Lehre, hier zuerst:
`MatDet`, `MatInverse`, `MatRref`, `EvalMatrixExpr`,
`PrgmOutLine`, `TrimLine`, `FindBlockEnd`). Diese
sieben sind jetzt nicht-`static`, bleiben aber
intern (keine Schnittstelle in `tlogic.goh`), mit
erklärendem Kommentar im Code.

## Bewiesen 1.9.2 (26. Dezember 2026, nur Basebox)

- Host-Prüfstand: 70.575 Prüfungen, 0 Fehler
  (7 neue zu Übergangs-/Hintergrund-Rechtecken;
  Hintergrund 640×480: 23.648 von 307.200 Punkten,
  350×510: 25.464 von 178.500).
- Bau NC/EC: 0 Compiler-Warnungen (Glue-Warnungen
  zu großen Code-Ressourcen wie bisher). Größen:
  `ti84.geo` 167.992 Byte, `ti84ec.geo` 234.348
  Byte. Importe nur `geos`/`ui`/`ansic`.
- Basebox NC (640×480, 50.000 Cycles, `shots192/`):
  Start „RAD 1.9.2“, `1+1` = 2.00 per Maus-Tasten,
  F11 mehrfach hin/zurück, in Vollbild getippte
  „7“ nach Zurückschalten im kleinen Fenster
  sichtbar (keine veraltete Szene), GRAPH-Parabel
  klein/voll, Info „Version 1.9.2“ mit JME-Logo
  und ESC, Beenden und GEOS bis DOS-Prompt.
  F11-Zeiten Szene stabil, gleicher Ablauf:
  vorher 1.9.1 klein→voll 0,46–0,50 s,
  voll→klein 1,81–2,10 s; nachher 1.9.2
  klein→voll 0,45–0,59 s, voll→klein 0,45 s ab
  dem zweiten Wechsel (erster Rückwechsel 1,78 s,
  System malt Desktop dahinter nach). Ehrlich:
  Basebox schneller als Johannes' Hardware.
- Basebox EC: Start, `1+1` = 2.00, F11 hin/zurück,
  Beenden, DOS-Prompt.
- Seitentafeln im Maximiert-Bild erscheinen wie
  schon in 1.9.1 je nach Größenereignis (Schwelle
  `bl > 170`), keine 1.9.2-Änderung.
  „GEOS.INI damaged“ beim Beenden wie bisher
  Altbestand der Testumgebung.

## Bewiesen (26. Dezember 2026, nur Basebox)

- Referenzbau 1.9 vor dem Umbau: gleiche Größen
  (165.386/230.370 Byte), Importe `geos`/`ui`/`ansic`.
- Host-Prüfstand: 70.568 Prüfungen, 0 Fehler
  (gleiche Zahl wie 1.9, keine Warnungen).
- Bau NC/EC: 0 Compiler-Warnungen (Glue-Warnungen
  zu großen Code-Ressourcen bleiben wie bisher).
  Größen: `ti84.geo` 165.936 Byte, `ti84ec.geo`
  230.740 Byte. Importe nur `geos`/`ui`/`ansic`.
- Basebox NC (640×480, `shots191/`): Start
  „RAD 1.9.1“, `1+1` = 2.00 (Maus-Tasten +
  Tastatur-ENTER), Y=-Editor und GRAPH-Parabel
  (`Y1=X^2-4`), 2nd-/ALPHA-Ring, Vollbild und
  zurück (F11), Minimieren/Wiederherstellen,
  Info „Version 1.9.1“ mit JME-Logo und ESC,
  Beenden und GEOS bis zum DOS-Prompt verlassen.
- Basebox EC: Start, `1+1` = 2.00, GRAPH, Beenden.
- Ehrlich: kein Test auf Johannes' Hardware
  (Coprozessor-Pfad, Farben Rot/Blau in Basebox
  vertauscht, Aufbauzeit). Der „GEOS.INI damaged“-
  Dialog beim Beenden tritt in dieser Testumgebung
  auch mit der Original-1.9 und mit sauberer INI
  auf (Altbestand der Test-INI), keine
  1.9.1-Regression – Kontrolltest mit 1.9 gemacht.

## Dank

Danke an Rainer (RainerB), Jirka Kunze und Wilfried
für die Kritik an `.goh`-Implementierungen und
kryptischen Namen, die in diesem Umbau aufgenommen
wurde.
