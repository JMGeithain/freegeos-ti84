##############################################################################
#
#  PROJEKT:   Ti84 1.9.2 fuer FreeGEOS
#  DATEI:     ti84.gp  -  Geode-Parameter fuer den GLUE-Linker
#
#  Programmname "Ti84", Dateiname ti84.geo bzw. ti84ec.geo
#  (Fehlerpruef-/Echtfarben-Fassung). Eine davon gehoert
#  in den Ordner WORLD.
#
##############################################################################

name     ti84.app
longname "Ti84"

# Kennung TI84 mit eigener Hersteller-ID 16506 (Programm und
# Icon). Johannes' andere Apps nutzen u. a. GDRM, GWEI, METR,
# NOTS, GTSF; TI84 ist frei.
tokenchars "TI84"
tokenid    16506

type   appl, process, single
class  GProcessClass
appobj GApp

heapspace 6000
# Stack grosszuegig: Parser-Rekursion, Graphen-Abtastung und
# Zeichen-/Video-Treiber laufen auf demselben Stapel.
stack     16000

library geos
library ui
# KEINE Math-/Watcom-Float-Bibliothek (1.6/1.7): Die
# double-Stubs bringt Ti84 selbst mit (tsoft.asm, public
# deklariert) und rechnet rein ganzzahlig in eigener
# Software (tsoft.goh). Der Weg ueber watcomc/Math-
# Library und den Coprozessor-Pfad des Zielsystems
# lieferte auf Johannes' System 1+1 = 0. ACHTUNG (1.7):
# Glue linkt watcomc hartcodiert dazu, sobald ein
# Watcom-FP-Extern (__FDA & Co.) referenziert wird
# (Tools/glue/pass1ms.c); in 1.6 fehlten ausserdem die
# public-Deklarationen, die eigenen Stubs waren toter
# Code. Darum heissen die eigenen Stubs TiFDA usw.,
# tools/rename_stubs.py benennt die Referenzen im
# Compiler-Objekt vor dem Glue-Lauf um, und
# tools/check_imports.py prueft vor jeder Uebergabe die
# Importtabelle: watcomc/math duerfen nicht als
# Direktimport auftauchen.
library ansic

resource AppResource  ui-object
resource Interface    ui-object
# Die Zeichenflaeche laeuft im UI-Thread.
resource Content      ui-object
resource ICONRESOURCE ui-object
resource StringsUI    lmem read-only shared
# Code in mehreren Segmenten, damit keines zu gross wird.
# ALLE Code-Ressourcen sind no-discard (1.2): Fast jedes
# Segment enthaelt neben Code auch Daten, auf die direkt
# zugegriffen wird (CalcCode3: Variablen/Listen/Y-Funktionen,
# CalcCode4: Parser-Zustand und Funktions-Tabelle mit
# Zeigern, CalcCode5: Statistik-Puffer, CalcCode8: TVM,
# Einheiten-/Element-Tabellen mit Zeigern, DrawCode2:
# Programme und Tasten-Tabelle mit Zeigern). "read-only"
# allein macht eine Ressource beim Glue-Linker verwerfbar;
# in 1.1 war nur DrawCode2 no-discard. Wird ein Daten-
# Segment unter Speicherdruck verworfen und an anderer
# Adresse neu geladen, zeigen Zeiger und Zustand ins Leere
# - eine KR-07-Klasse (GeoWeihnacht-1.3-Lektion). Das
# kostet dauerhaft Speicher, beseitigt aber diese Klasse.
resource SoftCode     code read-only shared no-discard
resource SoftStub     code read-only shared no-discard
resource DrawCode     code read-only shared no-discard
resource DrawCode2    code read-only shared no-discard
resource CalcCode     code read-only shared no-discard
resource CalcCode2    code read-only shared no-discard
resource CalcCode3    code read-only shared no-discard
resource CalcCode4    code read-only shared no-discard
resource CalcCode5    code read-only shared no-discard
resource CalcCode6    code read-only shared no-discard
resource CalcCode7    code read-only shared no-discard
resource CalcCode8    code read-only shared no-discard
resource DrawCode3    code read-only shared no-discard
resource DrawCode4    code read-only shared no-discard

export GContentClass
export GTiClass
