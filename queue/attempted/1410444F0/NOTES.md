
## 2r-l38k (claude), 2026-12-31 07:01:57Z

- 2r-l38k, Dec 31: PopcornFX sampler for 4-bit RGBA; twin of the matched 0x1410446F0, and all of the arithmetic is right. Open: the bounds of the clamp. The original branches once on the wrap flag, keeps both bounds as temporaries on the stack ([rsp] and [rsp+10h], swapped between the two arms) and reads them through two pointers; that also makes the stack cookie. Here a ternary of class temporaries keeps one of them in memory and the other in a register. Plain pointers and arrays are optimised away altogether. Near source: docs/handoff/lane38b/1410444F0.near.cpp
