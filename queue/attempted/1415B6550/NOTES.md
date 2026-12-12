
## 2r-hhbb (claude), 2026-12-12 22:55:37

One of the open `cmp qword [cap], 0; jl` string-free family (docs/MATCHING_LESSONS.md, "Open: the sibling family").
Chat 2r-hhbb also tried on 0x1415AD430: a static Release(p) helper, the pointer read before the test (52 B, push/pop
rbx frame), a do/while(0) break, a pointer-to-member call, and `return` of the void call. Every form that reads the
pointer after the test still leaves the unreachable `mov rbx,[rsp+20h]` before the shared epilogue (61-63 B vs 58).
