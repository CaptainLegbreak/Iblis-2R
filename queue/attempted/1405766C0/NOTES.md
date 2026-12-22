
## 2r-cx7a (claude), 2026-12-22 08:20:30Z

Ported from the EnTT swap family; 15 bytes at +0xad. After the call the original has cmp [rsp+30h],0 (the inlined destructor's owned test) before it copies the int at +0x68 from the temporary to the element; ours copies first. Flat struct and nested vector member both give the same order.
