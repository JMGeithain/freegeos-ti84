#!/usr/bin/env python3
# Ti84 1.7: Watcom-Stub-Referenzen im Compiler-Objekt umbenennen.
#
# Warum: Der Watcom-Compiler erzeugt fuer double-Operationen
# Aufrufe an __FDA, __FDS usw. Der Glue-Linker linkt die
# watcomc-Library hartcodiert dazu, sobald ein solches Extern
# referenziert wird (pcgeos Tools/glue/pass1ms.c,
# MSObj_IsWatcomFloatingPoint) - eigene Stubs gleichen Namens
# melden dann "already defined", und ohne public-Deklaration
# waren die eigenen Stubs in 1.6 toter Code (Johannes: Home
# 1+1 = 0, FP-Test mit Konstanten OK).
#
# Darum heissen die eigenen Stubs in tsoft.asm TiFDA, TiFDS ...
# (gleiche Laenge), und dieses Skript benennt die Referenzen im
# Objekt entsprechend um, bevor Glue laeuft. Danach importiert
# die fertige .geo watcomc nicht mehr (check_imports.py).
#
# Aufruf: rename_stubs.py ti84.obj [ti84.eobj ...]

import sys

STUBS = ["__FDA", "__FDS", "__FDM", "__FDD",
         "__EDA", "__EDS", "__EDM", "__EDD",
         "__FDC", "__EDC", "__FDN",
         "__FDI4", "__FDU4", "__I4FD", "__U4FD"]


def rename(path):
    # OMF-Objekt: Records aus Typ, Laenge (inkl. Pruefsumme)
    # und Daten; die Byte-Summe jedes Records ist 0 mod 256.
    # Nach dem Umbenennen die Pruefsumme des Records neu
    # setzen, sonst meldet Glue "invalid object record".
    data = bytearray(open(path, "rb").read())
    total = 0
    pos = 0
    while pos < len(data):
        length = data[pos + 1] | (data[pos + 2] << 8)
        end = pos + 3 + length
        if length == 0 or end > len(data):
            print(f"{path}: kein OMF-Objekt (Record bei {pos})",
                  file=sys.stderr)
            return False
        record = bytes(data[pos:end])
        changed = False
        for name in STUBS:
            old = name.encode() + b"\x00"
            if old in record:
                new = ("Ti" + name[2:]).encode() + b"\x00"
                total += record.count(old)
                record = record.replace(old, new)
                changed = True
                print(f"{path}: {name} -> Ti{name[2:]}")
        if changed:
            record = bytearray(record)
            record[-1] = (-sum(record[:-1])) % 256
            data[pos:end] = record
        pos = end
    if total == 0:
        print(f"{path}: keine Stub-Referenzen gefunden!",
              file=sys.stderr)
        return False
    open(path, "wb").write(data)
    return True


if __name__ == "__main__":
    if len(sys.argv) < 2:
        print(__doc__)
        sys.exit(2)
    ok = all(rename(p) for p in sys.argv[1:])
    sys.exit(0 if ok else 1)
