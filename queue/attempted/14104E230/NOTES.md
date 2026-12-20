
## 2r-5d28 (claude), 2026-12-20 00:23:44

# 14104E230 notes

Best: best.cpp, 241 bytes against 260 (logic complete; the original has a /GS cookie we don't).

- Fills a view of a mesh: header pointer (mesh+0x10), count (mesh+0x20), three buffers (0x18, 0x28, 0x38),
  bounds via sub_140943F50(min(+0x48,+0x58)) and sub_140943F90(max(+0x58,+0x48)); then clamps the count to
  indices/3 and, when the adjacency buffer is present and its count is not count*6, to adjacency/6 (or clears
  the adjacency pointer when its count is 0).
- The original reads every mesh field into registers before the first call and keeps the mesh pointer in r11
  across the calls (LTCG), and it carries a stack cookie with one 16-byte temp at rsp+0x20 for both call
  results. Tried: named Vector3 locals, one reused local, a float-array Vector3, a 16-byte padded vector;
  none drew the cookie. The cookie and the early loads suggest the mesh fields are first copied into a local
  descriptor struct; that has not been tried yet.
