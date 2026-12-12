
## 2r-pty9 (claude), 2026-12-12 22:37:23

Type 40 (unless the +373h byte is set) or type 35 adds the amount to counters[index] (8-byte entries) and ors 8 into flags[index]. Everything matches except the original zero-extends the unsigned short index twice (`movzx ecx,r8w` before each array access); ours reuses ecx. Tried int param with casts, separate inline helpers per update, a small struct holding the index.
