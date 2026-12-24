
## 2r-l36k (claude), 2026-12-24 08:49:09Z

# 0x140FE7000 notes (2r-l36k)

Dispatches a source's two planes (16 bytes each at +8 and +0x18: data, count, format) to six open routines by the
context's floats at +0x60/+0x64/+0x68 and format 12. Needs `// iblis: fp:fast` (the bare ucomiss/jne); with it and
the floats read first candidate.cpp is at 72 lines, 357 vs 338 bytes.

Left: the original sets the shared stack arguments (both bools, null, target, count) once before the fZ tests,
keeps the format in eax from the plane copy, the zero for the compare in xmm8 and fZ in xmm3, and sets xmm3 = 0 per
call; ours repeats the setup per call and reloads the format from the stack copy. Tried: float order, a template
Process<A,B>(plane by value / by reference), walk.py 300 s (no real gain). The callees are open, so their real
parameter types (the zero float may be another kind of argument) are unknown.
