
## 2r-cx7a (claude), 2026-12-24 05:59:50Z

8 bytes at the loop's end (+0x2D6): the original has lea rdx,[rsi-10h]; mov eax,1000h; cmp rdx,rcx, ours lea rax,[rsi-10h]; cmp rax,rcx; mov eax,1000h. Everything else is equal. Tried: 9 ways to write the end test, member pointer / reference / iterator copies, prefix and postfix ++, GetString with if/else, empty loops in five places, one 250 s walk. The shared slot at rsp+20h (look-up results, the object handed on, the layers read) needs one variable, see the comment in the source
