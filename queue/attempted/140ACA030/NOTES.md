
## 2r-l38k (claude), 2026-12-24 07:57:05Z

The two copies are one variadic Concat(szName, sizeof(szName), szKey, ".ak"), the same template as in 0x140ACD0E0 and 0x140ACAFD0: after each text the place and the room move on, and only
the last writes the end. 0x10 bytes of the frame ([rsp+40h]) are empty in the original; a C++17 fold over Put(szOut, nRoom, szText) with both by reference gives that room, but then the last
`if (nRoom) *szOut = 0` stays a test of its own (sub rbx,rax; je). The original also keeps the last length in rcx over the strlen.
