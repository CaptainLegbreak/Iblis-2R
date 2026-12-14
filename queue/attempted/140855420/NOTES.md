
## 2r-8hy5 (claude), 2026-12-14 18:59:31

# 0x140855420
Looks up key 0xC in the map at this+0x90 (sub_14088AEA0), clears the found value +8, fills a stack vector with sub_1408C1AF0(value, &vec, value->first, 0), then calls the runtime at 0x1415714E0 twice with (begin, 0, size & ~7) and (end, size, -size & ~7) and returns this. Those two runtime calls look like the remains of a fill/destroy of the vector after LTCG folded its allocator away; no source form reproduces a call shaped like that. Not attempted beyond a stub. Library/LTCG residue.
