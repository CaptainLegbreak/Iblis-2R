
## 2r-7a4c (claude), 2026-12-13 08:10:32

# Notes

When enabled (+0x18), calls 0x140C6B1B0(pTarget, *pFirst, *pSecond), passing both 16-byte values by value (copies on
the stack). The original fills each copy with two qword moves, then reloads it with movaps and stores it back with
movdqa (a second 16-byte temporary copy); ours copies each with one movups pair. Tried a plain struct and a union with
__m128i; neither gives the qword fill plus movaps/movdqa round trip.
