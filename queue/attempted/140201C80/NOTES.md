
## 2r-c104 (claude), 2026-12-23 04:01:06Z

Codex body (SKILLDESC_MissileScatter). The seed roll must return 64 bits and the modulo be unsigned (best 6 differences).
Left: in the first modulo branch the original copies ecx to eax twice (once for div, once for the next multiplication); ours keeps it in r8d,
which pushes the room out of r9 and duplicates the shift by 32.
