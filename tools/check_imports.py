#!/usr/bin/env python3
# Ti84 1.7: Importtabelle der fertigen .geo pruefen.
#
# Die double-Arithmetik darf auf keinem systemabhaengigen Weg
# haengen: watcomc/math/borlandc duerfen nicht als Direktimport
# auftauchen (in 1.6 stand watcomc darin, obwohl ti84.gp es
# nicht deklariert - Glue hatte es still dazugelinkt, die
# eigenen Stubs waren toter Code und Johannes bekam 1+1 = 0).
#
# Aufruf: check_imports.py [--geodump PFAD] ti84.geo [ti84ec.geo]
# geodump liegt im pcgeos-Baum unter bin/geodump.

import os
import re
import shutil
import subprocess
import sys
import tempfile

FORBIDDEN = {"watcomc", "math", "borlandc"}


def libraries(geodump, geo):
    # geodump will einen DOS-Dateinamen in Grossbuchstaben.
    with tempfile.TemporaryDirectory() as tmp:
        name = os.path.basename(geo).upper()
        if not name.endswith(".GEO"):
            name += ".GEO"
        shutil.copy(geo, os.path.join(tmp, name))
        out = subprocess.run([geodump, name], cwd=tmp,
                             capture_output=True, text=True)
    libs = re.findall(r"^\s*(?:Libraries:)?\s*\d+:\s+(\S+)\s+Library",
                      out.stdout, re.M)
    return libs


if __name__ == "__main__":
    args = sys.argv[1:]
    geodump = os.environ.get(
        "GEODUMP",
        os.path.expanduser(
            "~/workspace/freegeos-build/pcgeos/bin/geodump"))
    if args[:1] == ["--geodump"]:
        geodump, args = args[1], args[2:]
    if not args:
        print(__doc__)
        sys.exit(2)
    ok = True
    for geo in args:
        libs = libraries(geodump, geo)
        bad = FORBIDDEN.intersection(libs)
        print(f"{geo}: Importe {libs}"
              + (f"  FEHLER: {sorted(bad)}" if bad else "  OK"))
        ok = ok and bool(libs) and not bad
    sys.exit(0 if ok else 1)
