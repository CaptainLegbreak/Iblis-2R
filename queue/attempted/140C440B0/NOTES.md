
## 2r-whbo (claude), 2026-12-13 06:59:01

Callable copy into a buffer (std::function _Copy shape): base vtable 0x141717548, string member at +8 copied by sub_14005CDA0(dst+8, src->p8, src->q10), the member at +0x30 by sub_14008D6F0, then the derived vtable 0x14178FA00, return dst.
Ours is 10 bytes short: the original also saves rbx without ever using it (the open "unused rbx save" case in MATCHING_LESSONS, same as 14111BFC0); every instruction otherwise matches.
