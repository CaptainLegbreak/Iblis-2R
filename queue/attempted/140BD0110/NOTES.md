
## 2r-cx7a (claude), 2026-12-22 21:35:27Z

Same length (446) with registers left. Wanted: the entry in r8, the lookup staying in rcx, zero in eax, each converted value in ecx. The entry held in a union or a wrapped argument of FamilyFromNative frees r8, but then zero and the family value swap (eax/ecx) unless nFlags is stored after the family. The converters' forms are right (type: if (n != 0) {...} return -1; the others early returns).
