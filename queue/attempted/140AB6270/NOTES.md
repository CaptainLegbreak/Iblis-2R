
## 2r-mkh0 (esk), 2026-12-16 19:07:11

Compatibility: documented original image via guarded runner;105 recovered pages excluded.

159/155B. Tagged string move construction/assignment: new tag OR1, empty short storage, self check, compare allocation tag bits, copy or deep assign viaBCF100 when tags differ, otherwise transfer payload and reset source. Original loads source tag intoRCX and computes inline-buffer address only on small-string call path; ours computes buffer address intoRCX early and usesR9 for source tag, increasing branch/test/move widths4bytes. Initial correct tag/empty store scheduling restored by explicit cached tag.8 compiles: direct free pointer-return, cached-tag order, named union with typed heap payload and aggregate24B transfer, actual move ctor, masked-vs-shifted tag comparisons, const tag reference. All remain159B with same early buffer-addressCSE. Retained meaningful ctor+typed union. Need actual small-string class move helper to restore address lifetime/registers, rather than more equivalent tag spelling.
