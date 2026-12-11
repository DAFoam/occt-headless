#!/usr/bin/env bash
# Build out of tree from the trimmed OCCT source made by make-occt-source.sh.
set -euo pipefail
work=$1
package=$2
archive=vendor/OCCT-8.0.1-headless.tar.gz
echo "e233032ac8894484e23b0588ef594686f4273dc3f09c618d6452f8f0f6f2dc90  $archive" | sha256sum -c -
mkdir -p "$work/source" "$package/lib"
tar -xzf "$archive" --strip-components=1 -C "$work/source"

# The IGES reader includes a STEP enum even when the STEP toolkit is disabled.
export CPLUS_INCLUDE_PATH="$work/source/src/DataExchange/TKDESTEP/STEPControl${CPLUS_INCLUDE_PATH:+:$CPLUS_INCLUDE_PATH}"
cmake -S "$work/source" -B "$work/build" \
    -DCMAKE_BUILD_TYPE=Release '-DCMAKE_CXX_FLAGS_RELEASE=-O1 -DNDEBUG' \
    -DCMAKE_INSTALL_PREFIX="$work/install" -DINSTALL_DIR_LIB=lib \
    -DINSTALL_DIR_INCLUDE=include/opencascade -DBUILD_USE_PCH=ON \
    -DUSE_OPENGL=OFF -DUSE_GLES2=OFF -DUSE_XLIB=OFF -DUSE_FREETYPE=OFF \
    -DUSE_TK=OFF -DUSE_TBB=OFF -DBUILD_MODULE_Draw=OFF \
    -DBUILD_MODULE_Visualization=OFF -DBUILD_MODULE_ApplicationFramework=OFF \
    -DBUILD_MODULE_DataExchange=OFF -DBUILD_MODULE_ModelingAlgorithms=OFF \
    -DBUILD_MODULE_ModelingData=OFF -DBUILD_MODULE_FoundationClasses=OFF \
    '-DBUILD_ADDITIONAL_TOOLKITS=TKDEIGES TKBO TKMesh'
cmake --build "$work/build" --parallel "${CMAKE_BUILD_PARALLEL_LEVEL:-4}"
cmake --install "$work/build"

# Ship each real library under the SONAME requested by the loader.
for lib in "$work/install/lib"/libTK*.so; do
    dest="$package/lib/$(patchelf --print-soname "$lib")"
    cp -L "$lib" "$dest"
    patchelf --set-rpath '$ORIGIN' "$dest"
done
