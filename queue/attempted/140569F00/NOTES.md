
## 2r-iale (claude), 2026-12-21 16:38:55Z

# 0x140569F00

DIFF. 1396 vs 1365 bytes (+31), first difference +0x10, B0 vs C0. MSVC uses a 0x1450 frame vs 0x1440. Both pending lists, inline and heap storage, shared references, map updates and deferred requests are modeled. Tried different alignment, a cached vector reference and explicit copy order. Compare the base vector loads and the two local buffer offsets next.
