
## 2r-cx7a (claude), 2026-12-22 01:03:43Z

23 functions of 766 bytes (0x1413B3EE0, 0x1413B4680, ...). Every instruction is there but `mov [rsp+0xe8],r14` and its reload: the original saves r14 around the first swap and never uses it. About 20 shapes of the capturing function object tried (lambda, by-value and reference parameters, CopyFrom members, holders, explicit destructors). See the lesson on a register saved but never used (0x14150D470).
