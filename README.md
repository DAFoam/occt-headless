# occt-headless

`occt-headless` provides the **Open CASCADE Technology 8.0.1** operations used by the MDO wing agent to read, section and triangulate IGES geometry, under the agent's `OCP` imports. The CPython 3.12 wheel targets x86-64 Linux with glibc 2.28 or later. OCCT is built without OpenGL, X11 or any other display library, so it runs in headless containers and on HPC nodes.

## Install

```sh
python -m pip install --only-binary=:all: occt-headless==8.0.1.post1
```

Use a clean environment when switching from CadQuery OCP: both distributions install the same top-level `OCP` package.

## Release

The workflow `.github/workflows/publish.yml` builds the source distribution, builds the manylinux wheel from it with cibuildwheel, and runs `tests/check_iges.py` on the installed wheel.

1. Create a GitHub Actions environment named `pypi` in this repository.
2. On PyPI, add a pending trusted publisher for `occt-headless` with owner `DAFoam`, repository `occt-headless`, workflow `publish.yml` and environment `pypi`.
3. Run the workflow manually to build and test without publishing.
4. Set the release version in `pyproject.toml`, commit it, and push a matching tag such as `v8.0.1.post1`. The tag run publishes the wheel and the source distribution to PyPI.

[PyPI trusted publishing setup](https://docs.pypi.org/trusted-publishers/creating-a-project-through-oidc/)

## Source and licenses

OCCT is distributed under the GNU Lesser General Public License 2.1 with the Open CASCADE exception. The binding uses pybind11 under its BSD license. The license texts are in `LICENSE` and `licenses/`, and are installed with every wheel.

Every wheel also installs the complete corresponding source in `OCP/source/`: the OCCT source of the shipped libraries (`OCCT-8.0.1-headless.tar.gz`), the binding, and the build scripts. The wheel is compiled from exactly this archive; `build-occt.sh` checks its SHA-256.

The archive is the upstream OCCT 8.0.1 release without its `tests/` folder of test scripts, made by `make-occt-source.sh`. To recreate it, run `bash make-occt-source.sh OCCT-8.0.1.tar.gz` on Linux with the upstream archive (SHA-256 `0d6913eae4bcc09a3653ceced6dda1aec11c35a1513d4c06762c9b002092c68a`).

To rebuild, unpack the source distribution, or copy `OCP/source/` and move `OCCT-8.0.1-headless.tar.gz` into `vendor/`. Then, on x86-64 Linux with Python 3.12, a C++17 compiler and Make, run `python -m pip wheel . -w dist`. The wheel loads its OCCT libraries from `OCP/lib`, so a rebuilt or modified OCCT can replace them.

[Upstream OCCT 8.0.1 source](https://github.com/Open-Cascade-SAS/OCCT/tree/V8_0_1)

The test geometry `tests/onera_m6.igs` is the ONERA M6 wing surface from the NASA Turbulence Modeling Resource.
