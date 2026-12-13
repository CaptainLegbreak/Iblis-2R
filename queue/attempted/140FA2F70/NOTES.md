
## 2r-whbo (claude), 2026-12-13 08:23:51

Every byte matches except the rbx save slot: the original saves rbx at [rsp+0x10] (rdx's home) and leaves rcx's home
unused; ours saves at [rsp+0x08]. The body needs `void** volatile pVtbl` and `Shared* volatile pShared` to keep the
vtable store ahead of the member load. Tried an unused second parameter and an inline release helper: the save slot
does not move. Sister functions 0x140FA2F70 / 0x140F9CF70 (one tail-calls the other) behave the same; likely an LTCG
frame choice.
