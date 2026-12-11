"""Check the installed wheel's dependency tree, bundled source, and IGES reading and sectioning."""
import hashlib
import re
import subprocess
import sys

from pathlib import Path

from OCP import _native
from OCP.Bnd import Bnd_Box
from OCP.BRepAlgoAPI import BRepAlgoAPI_Section
from OCP.BRepBndLib import BRepBndLib
from OCP.IGESControl import IGESControl_Reader
from OCP.IFSelect import IFSelect_RetDone
from OCP.TopAbs import TopAbs_EDGE
from OCP.TopExp import TopExp_Explorer
from OCP.gp import gp_Dir, gp_Pln, gp_Pnt

dependencies = subprocess.check_output(["ldd", _native.__file__], text=True)
assert "not found" not in dependencies, dependencies
assert not re.search(r"lib(?:GL|EGL|OpenGL|TKOpenGl|GLES|X11)", dependencies), dependencies
reader = IGESControl_Reader()
assert reader.ReadFile(sys.argv[1]) == IFSelect_RetDone and reader.TransferRoots() > 0
shape = reader.OneShape()
bounds = Bnd_Box()
BRepBndLib.AddOptimal_s(shape, bounds, False, False)
y = (bounds.CornerMin().Coord()[1] + bounds.CornerMax().Coord()[1]) / 2
cut = BRepAlgoAPI_Section(shape, gp_Pln(gp_Pnt(0, y, 0), gp_Dir(0, 1, 0)), False)
cut.Build()
assert TopExp_Explorer(cut.Shape(), TopAbs_EDGE).More(), "IGES section returned no edges"

# The wheel must carry the exact OCCT source used for its libraries (LGPL 2.1).
source = Path(_native.__file__).parent / "source"
archive = hashlib.sha256((source / "OCCT-8.0.1-headless.tar.gz").read_bytes()).hexdigest()
assert archive == "e233032ac8894484e23b0588ef594686f4273dc3f09c618d6452f8f0f6f2dc90", archive
for name in ("binding.cpp", "build-occt.sh", "make-occt-source.sh", "setup.py"):
    assert (source / name).is_file(), f"Missing bundled source file {name}"
print("occt-headless check passed")
