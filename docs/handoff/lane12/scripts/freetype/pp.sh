#!/bin/bash
# pp.sh VER -> preprocess every module into pp/VER/name.cpp
V=$1; S=/root/ftdl/src/freetype-$V; O=/root/ftdl/pp/$V; mkdir -p $O
for f in base/ftbase base/ftinit base/ftsystem base/ftglyph base/ftbitmap base/ftbbox base/ftmm base/ftstroke base/ftsynth base/fttype1 base/ftbdf base/ftcid base/ftfstype base/ftgasp base/ftwinfnt base/ftlcdfil base/ftdebug truetype/truetype cff/cff type1/type1 psaux/psaux psnames/psnames pshinter/pshinter sfnt/sfnt smooth/smooth raster/raster autofit/autofit cid/type1cid pcf/pcf bdf/bdf pfr/pfr type42/type42 winfonts/winfnt gzip/ftgzip lzw/ftlzw cache/ftcache; do
 [ -f $S/src/$f.c ] || continue
 gcc -E -P -x c++ -nostdinc -undef -U__STDC__ -D_WIN32 -D_WIN64 -D_M_X64=100 -D_MSC_VER=1928 -DFT2_BUILD_LIBRARY -I/root/ftdl/stub -I$S/include -I$S/src/$(dirname $f) $S/src/$f.c -o $O/$(basename $f).cpp 2>$O/$(basename $f).err || grep -m2 error $O/$(basename $f).err
done; ls $O/*.cpp | wc -l
