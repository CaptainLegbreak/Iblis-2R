
## 2r-8hy5 (claude), 2026-12-14 05:21:18

Generated-message ByteSizeLong: has-bits at +0x10 (low byte gate), bit0 adds 2, bit1 adds 1 + the string-size helper sub_140A6BCC0 on +0x18 (plus its tag byte), bit2 adds 2, bit3 adds 2; then the unknown-fields size (sub_140A6CFB0 on +8 when its container and +8 are set); stores the cached size at +0x14 and returns it. Not attempted beyond the run: it combines two known release families, shr-form has-bit tests (`shr eax,1; test al,1` per bit, as 1413C5F70) and LTCG register knowledge across the runtime size helpers (the running total stays in volatile r8d/r10d across both calls with no saved register, as 1413CB510).
