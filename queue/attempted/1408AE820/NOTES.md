
## 2r-m19c (claude), 2026-12-22 12:11:42Z

# EQUAL, waiting for the verifier's review of a dropped argument

`best.cpp` compares EQUAL (204 bytes) with one dropped-argument setup removed: argument 0 (rcx) of 0x14083A080, the
unused first parameter of the range move (the same shape as argument 0 of 0x1408B7FF0, which the table already has for
0x1408B0180). `submit.py` takes it as it stands once 0x14083A080 -> [0] is in `build/ltcg_dropped_args.json`.

## 2r-qssz (claude), 2026-12-22 12:15:22Z

Found by automatic rewrites of the best earlier source (contrib/automut.py): only the form of a local, parameter, operand or neighbouring statement changed (hand).
