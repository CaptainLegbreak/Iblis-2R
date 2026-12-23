V=$1; D=src/freetype-tom$V; S=tom/libtommath-$V; rm -rf $D pp/tom$V; mkdir -p $D/include $D/src/tom pp/tom$V; cp $S/*.h $D/include/; cp $S/*.h $D/src/tom/; cp $S/*.c $D/src/tom/; rm -f $D/src/tom/{demo,test,timing}*.c $D/src/tom/bn*rand*.c $D/src/tom/bn*prime_random*.c
(cd $D/src/tom; for f in $(ls bn*.c); do echo "#include \"$f\""; done > tom.c)
gcc -E -P -x c++ -nostdinc -undef -U__STDC__ -D_WIN32 -D_WIN64 -D_M_X64=100 -D_MSC_VER=1928 $2 -Istub -I$D/include -I$D/src/tom $D/src/tom/tom.c -o pp/tom$V/tom.cpp 2>&1 | grep error | head -5
