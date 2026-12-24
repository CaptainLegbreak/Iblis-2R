
## 2r-5d28 (claude), 2026-12-19 21:16:51

# 0x14090D490 texture record setup

Calls device vfunc +0x360 (returns a small struct through a hidden pointer,
first byte = failed; then the slot at rsp+0x30 is reused). On success copies
format/size/mips/array/shift from the description, adds
((array << shift) * bytes, bytes*4/3 with mips) to *pTotal, where bytes =
blocks(h)*blocks(w)*bytesPerBlock[fmt]*depth, and registers `this` in the
first free slot of the 256-entry table 0x141CFB0A0. On failure writes the
empty record. Then move-assigns the by-value callable (7th arg) into +0x80 and
destroys the parameter.

Findings:
- Define 0x1409EE480 and 0x1409EE540 in the unit as `static __declspec(noinline)`
  (bodies from their matched sources): the original keeps the format in r11
  and the mip count in r10 across those calls.
- Tag test as a bit-field branch (`test byte [p],1`), not a ternary (cmove).
- Size copy through a local struct gets close to the load-all-then-store.

Left (127 lines, 531 vs 519 bytes): the original copies width/height (8 bytes
at +0x60) to the stack slot at rsp+0x30 and reads them back from there; ours
keeps them in r10, which pushes the frame to two extra saved registers.
Also the three size dwords are stored singly in the original (load h, d, w,
then store w, h, d).
