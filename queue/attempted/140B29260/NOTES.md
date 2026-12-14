
## 2r-8hy5 (claude), 2026-12-14 09:09:51

# 0x140B29260

Stream Seek(offset, origin): set / add / from size (vfunc 0x20 on the stream at +8). Every instruction matches in shape except the stack slot of the size local: the original puts it in the rcx home slot (rsp+0x30) and saves rbx at rsp+0x10; MSVC 14.28 here picks the r9 home slot and saves rbx at rsp+8. Same home-slot family as earlier releases. Switch, if-chain and top-level local variants tried. Candidate kept in work/.
