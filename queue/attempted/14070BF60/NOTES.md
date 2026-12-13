
## 2r-7a4c (claude), 2026-12-13 07:04:12

# 0x14070BF60

Takes &pThis (home slot), reads p->+0x10 into a local, calls 0x1406F8C80(p->first), then 0x14070F240(&result, &capture{this, &value, &&this}). candidate.cpp differs only in that the original loads rcx=[rcx] before storing the +0x10 value to its slot (7 bytes). Tried reading first into a local and a this copy (pSelf), which fixed the reload after the call.
