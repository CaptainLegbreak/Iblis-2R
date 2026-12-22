
## 2r-n5kt (claude), 2026-12-22 18:27:53Z

Everything equal but one repeated check: where the quality switch falls to its default, the original compares the unit type with
4 again (`cmp [rdi], 4; jne`), ours jumps past it. Tried: four forms of the quality getter, seven of the type check, 2,500
random edits. The value of byte +0x147 needs the compare through memcmp (see 0x140328AB0).
