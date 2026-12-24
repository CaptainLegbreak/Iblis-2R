# Regenerating Source/Proto/*.pb.h and *.pb.cc

Work folder: `PB_WORK` (default `work/protobuf`, git-ignored).

1. Unpack protobuf 2.6.0's release archive there as `protobuf-2.6.0`, apply `protobuf_blz.patch` (`patch -p1`), and build
   `protoc` in `protobuf-2.6.0/b` (`../configure --disable-shared && make -C src protoc`).
2. Run it over Source/Proto's `.proto` files: `protoc -I. -I<protobuf-2.6.0>/src --cpp_out=$PB_WORK/gen1 <files>`.
3. `base/`: Source/Include as it was before the full protobuf headers came in (commit f786f4bd97):
   `git archive f786f4bd97 Source/Include | tar x -C $PB_WORK/base`.
4. `pblines.py gen1` checks the line numbers and writes `pad.json`. `pbprep.py` writes `pt/` and `pl/` (the files as this
   project includes them) and `ov/` (the headers).
5. `pball.py` compiles every file under each inlining profile and compares every known function. `pbharvest.py` reads the
   addresses of all symbols from those that agree (`sym.json`). Run `pbprep.py` again: it now writes the `x.ltcg.h`.
6. `pbinstall.py` puts the result in Source/Proto and Source/Include, addresses marked.

`Source/Include/google/protobuf` has switches added since step 6 (`IBLIS_KEPT_*`, `IBLIS_WRITER`): keep them when installing again.

`pbaccessors.py` finds the accessors retail keeps out of line through the parsers that call them, and marks them in the `.pb.h` files: run it
after `pbinstall.py`.
