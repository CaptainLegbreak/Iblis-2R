
## 2r-whbo (claude), 2026-12-12 06:51:40

Uses rcx after `call 0x1407E3050` without saving it: LTCG knew that the callee leaves rcx alone (link-time register
allocation across the call). A unit compiled alone has to keep `this` in a callee-saved register, which adds push rbx/mov.
The fill (x=y=z=f, return p) is right. Same LTCG case as docs/MATCHING_LESSONS.md asks to be recorded.
