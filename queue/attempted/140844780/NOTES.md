
## 2r-8hpw (claude), 2026-12-19 23:17:19

# 0x140844780: begin() of a two-pool entity view (EnTT-style view iterator)

Shape: leading pool at view+0x18 (null gives an all-zero iterator); iterator = {first, last, it} packed iterators
over the leading pool's packed entities (+0x20) plus one unchecked pool (the view's other pool, pools at +8 then +0);
then `if (it != last && !valid()) while (--it != last && !valid());` with the first valid() an out-of-line call
(0x1404C61B0) and the loop's valid() inlined.

Best source (best.cpp, 391 vs 395 bytes): ctor takes the three packed iterators by value, compares against the
`tTo` parameter (so the loop compares with 0, `sub r10,1; je`), iterators from inline PackedBegin/PackedEnd helpers
so they are stored as temporaries and copied with movups, `return pLeading ? MakeIter(...) : ViewIter_1404C61B0();`.

Still differs:
- original keeps the return pointer in rdi and `this` in r9, loads pool +8 late and pool +0 after the first compare
  (an Unchecked() member returning a small array struct gets that load order, but then the two ternary arms get
  separate result temporaries and the frame grows to 0xC0).
- zero arm: original zeroes the three iterators with three xorps registers (xmm0..2) and stores aUnchecked=rcx(0);
  ours reuses one xmm0. Building the zero arm through the full ctor with empty iterators gives the three xorps
  but a second temporary.
- copy-out: original copies the last qword through rax; ours uses movsd.
