
## 2r-7a4c (claude), 2026-12-13 08:22:07

# Notes

Bounds problem: build/functions.json lists 98 bytes, but the body continues past +0x62 (the type-check loop exits to
code after it) and ends at 0x1401EAB4A (about 586 bytes, saves r14/r15 later). match.py compares 98 bytes, so no
source can be EQUAL until the bounds are fixed. The candidate is only the head: find the "background" widget through
0x140667550 and walk its type chain against 0x14066BE80.
