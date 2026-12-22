
## 2r-fr7q (claude), 2026-12-22 03:03:26Z

## 2r-fr7q, 2026-12-22
Compiler-made deleting destructor (vtable 0x1417AFD18: this vdtor, then 0x140F15CB0). best.cpp is 3 bytes off: the
order is right once the buffer at +0x28 and the shared pointer at +0x18 are members with their own destructors
(buffer: free through the hook then null; shared: InterlockedExchangeAdd -1, on 1 virtual dtor + hook free).
Only the prologue differs: the original saves rsi in r8's home slot ([rsp+0x18], restored from [rsp+0x40]), ours in
rdx's ([rsp+0x10]). Tried: a plain-function form like the verified 0x140FF1FB0 (worse), a novtable base, an
out-of-line inline destructor.
