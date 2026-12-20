
## 2r-5d28 (claude), 2026-12-20 01:08:25

# 14066DE50 panel layout

best.cpp builds 488 bytes against 500. The control flow, the GetRect calls and every field match; what differs is stack slots and a few register choices.

- This is a D2UIWidgetStrc subclass with two embedded widgets, at +0x580 (content) and +0x718 (view). Each GetRect is inlined one level and calls the real member for the parent.
- Defining D2UIWidgetStrc and GetRect in an anonymous namespace (noinline) lets the caller keep r8 to r11 live across the call, as the original does. Without it, three callee-saved registers get pushed.
- The original knows GetRect writes no memory: it reads each fit flag once, and for the view widget it only needs the position, so it never calls GetRect for the parent. best.cpp copies that by hand: the fit flag is passed into the inline helper, and a position-only helper skips the call.
- Still different: the original puts every parent result at rbp-0x10 and every rect result at rbp-0x20 (frame 0x40); ours spreads them (frame 0x50). The original splits the view position into r11/rbx, and it stores the summed view position Y before X.
- Tried: noalias on GetRect (no effect), operator+ for the position, a whole-point size store, and explicit Y-then-X stores.
