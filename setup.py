"""Build the extension against the bundled OCCT source and stage its shared libraries."""
import shutil
import subprocess
from pathlib import Path

from pybind11.setup_helpers import Pybind11Extension
from setuptools import setup
from setuptools.command.build_ext import build_ext

# The complete corresponding source of the shipped OCCT libraries and binding.
# LGPL 2.1 requires it to accompany the binaries, so every wheel installs it in OCP/source.
SOURCE_FILES = ["vendor/OCCT-8.0.1-headless.tar.gz", "binding.cpp", "build-occt.sh", "make-occt-source.sh",
                "setup.py", "pyproject.toml", "MANIFEST.in"]


class BuildOCCT(build_ext):
    def build_extensions(self):
        """Build OCCT into a private prefix before linking the Python extension."""
        work = Path(self.build_temp).resolve() / "occt"
        extension = self.extensions[0]
        package = Path(self.get_ext_fullpath(extension.name)).resolve().parent
        subprocess.run(["bash", "build-occt.sh", str(work), str(package)], check=True)
        prefix = work / "install"
        extension.include_dirs.append(str(prefix / "include/opencascade"))
        extension.library_dirs.append(str(prefix / "lib"))
        extension.extra_link_args.append(f"-Wl,-rpath-link,{prefix}/lib")
        super().build_extensions()
        (package / "source").mkdir(exist_ok=True)
        for name in SOURCE_FILES:
            shutil.copy2(name, package / "source" / Path(name).name)


setup(
    ext_modules=[Pybind11Extension(
        "OCP._native", ["binding.cpp"], cxx_std=17,
        libraries=["TKDEIGES", "TKXSBase", "TKMesh", "TKBO", "TKBRep", "TKTopAlgo",
                   "TKGeomBase", "TKG3d", "TKG2d", "TKMath", "TKernel"],
        runtime_library_dirs=["$ORIGIN/lib"],
    )],
    cmdclass={"build_ext": BuildOCCT},
)
