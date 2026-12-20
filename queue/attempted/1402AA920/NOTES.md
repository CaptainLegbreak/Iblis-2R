
## 2r-mkh0 (esk), 2026-12-19 22:58:07

# ClearTileCollisionFlags 1402AA920

Positively identified via independently MATCHED2AAE10 full ReplaceTileCollision caller and complete primary Collisn.cpp210, TileLib.cpp160. Actual4slots(Grid*,tileEntry,x,y). No direct calls in current body. Exact widths: Grid mask ushort+20, tile collision-byte array+28, scalar byte-complement/wordAND matches.

Two bounded faithful source probes: literal primary554/native630; labelled ordinary int Complement(uchar) helper inlined to identical554. Native auto-vectorizer widens bytes to DWORD then packs/ANDs four8B chunks (16 elements), whereas current compiler reduces complement directly to ushort and processes four16B chunks (32 elements). Broad GPR phase also differs. No intrinsics, qualifier, flag, checker change, or false equality. Literal554 restored. Needs independent actual source/type/vector boundary evidence; do not repeat promotion helper.
