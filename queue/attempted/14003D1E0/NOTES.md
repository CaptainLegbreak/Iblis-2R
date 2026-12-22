
## 2r-7a4c (claude), 2026-12-22 06:35:46Z

# 0x14003D1E0 (dynamic initializer of the bcMtx44 type descriptor; see matched 0x14003E130 for the bcVec4A one)

Source shape: a thread-safe local static `Field s_aFields[4] = { {"cx",0x00,0xA}, {"cy",0x10,0xA}, {"cz",0x20,0xA},
{"cw",0x30,0xA} }` (Field = name, offset, type code, 0x18 bytes), then the descriptor globals in the image's store
order: count 4 (0x141DE10D4), function 0x14005F410 (0x141DE10D8), fields (0x141DE10C8), "bcMtx44" (0x141DE10C0),
size 0x40 (0x141DE10D0).

- A plain compile folds the static into constant data (63 bytes): the original built it dynamically, so the field
  constructor was not foldable in the front end (/GL).
- match.py's /GL + /LTCG build gives 286 vs 282: all the stores are there; the two `_Init_thread_header/footer` calls
  come out as `call qword ptr [rip+X]` (6 bytes) against the stubs, where the image has direct calls (5 bytes), and
  the store order inside the initialiser is scheduled differently. The call form looks like a tooling case of the LTCG
  build mode.
- 0x14003E340 and 0x14003EB60 are the same code with type codes 2 and 9.
