
## 2r-cx7a (claude), 2026-12-23 01:55:18Z

Everything lines up but one thing: the original divides by the scale at +0x1F0 twice from memory (divps xmm,[rcx+1F0h]); ours loads it once into a register, which shifts all the others and the frame. y1 (Yzx with a local copy) has the right instruction order; its home alias of vOffset is wrong (it overwrites parameters) and only for the diagnosis: a one-member struct does the same. Reads through other types, one-trip and empty loops, setr of the four floats, walk (2100) don't give two loads.
