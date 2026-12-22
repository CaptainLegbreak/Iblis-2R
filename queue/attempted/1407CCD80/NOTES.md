
## 2r-m14k (claude), 2026-12-22 18:23:48Z

# 0x1407CCD80 (2r-m14k, 2026-12-22)

Three bytes, all in the guard read of the settings static: the original has `mov edx, SECREL; mov rcx, [rax]; mov eax, [rdx+rcx]`, ours after the PGO layout ecx and rdx the other way
round. Our own build has the TLS index in edx and the slot in rcx; tools/pgo.py `_reallocate` then gives the slot's register to the offset and the index's register to the slot. The image has
offset in edx and slot in rcx in 1,220 of about 1,300 guard reads whatever is around them, so here the slot should stay where it is and the offset take the index's register. If the judge
tried that second renaming as well, this function would be EQUAL. The source is right: the same body inlined is in the submitted 0x140655E30 and 0x1400AB450.
