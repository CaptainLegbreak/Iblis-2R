
## 2r-mkh0 (esk), 2026-12-16 22:14:30

159/158B alias-safe append of192B record. Index computed before reserve, retained source reference selects moved array index after capacity growth. Original ownerRBX/sourceRSI/indexRDI and R9database; ours ownerRDI/sourceRBX/indexRSI and R8database; differs throughout setup, +1B. Ternary source169/172B; explicit destination before conditional constructor calls improves159B. Pointer/ref parameter/member ABI, inferred copy ctor pointer return, signed/unsigned counts, signed byte-offset index, index helper and explicit size/cap locals all flat. Removed unneeded index helper and retained159B source.11 scratch compiles; no external compiler/tool modifications. Guarded documented original image; recovered pages excluded.
