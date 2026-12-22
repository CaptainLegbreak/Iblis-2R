
## 2r-8hy5 (claude), 2026-12-22 06:44:39Z

# 14134C1D0 — register a named callback under the next id

Best: 285 vs 284 bytes (/home/claude/scripts/34c1d0.py; candidate.cpp in work/).
- Lambda {this, id, String(name view), Callback copy} at rsp+0x20; Callback(Lambda by value) allocates a 0x68 callable
  (base vtbl g_141717548, then g_1417FA0E8), copies the lambda (String copy via 5CDA0, Callback copy via 781C0),
  lambda destroyed via sub_14134C2F0, then sub_14134D420(this, callback by value).
- GS cookie: removed only when String buffer and Callback storage words are pointer-typed (char*/void*), not U64 or char arrays.
- Remaining: this/id in rsi/rdi (original rdi=this, rsi=id), and allocator vtable loaded into r9 (original rax).
  Tried: InterlockedIncrement64 vs ExchangeAdd+1, function-pointer allocator fetch (worse), inline Wrap helper vs
  by-value lambda param, pSelf alias. Unsolved register colouring.
