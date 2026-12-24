
## 2r-l32k (claude), 2026-12-24 07:38:14Z

Everything is right but the third argument. It goes on to 0x14080C4E0 as its argument 2, which the reviewed table drops. With it passed
on (this source) the prologue is the image's (rbx in rcx's home, rbp and rsi pushed), but our `mov [rsp+18h], r8d` and its two reloads stay,
and the reloads move the setup of both calls: 13 instructions. With 0 passed on, both calls are right once `xor r8d, r8d` is taken out,
but rbp and rsi are then saved in the homes of r8 and r9 (22 instructions).
So the original kept r8's home for the argument and lost the store together with the dropped argument. Tried for a home that is taken and
not written: 20 no-op uses of the argument, 11 types for it, ParamHold on every set of parameters, a dropped buffer (reserves all four homes).
A tool pass could settle it: compile the copy without the callee's argument, but with our own parameter still counted as used.
