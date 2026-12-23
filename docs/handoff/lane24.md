# Lane 24 (chat 2r-l24p), from Dec 23 2026

Took over from lane 15 (lane15.md). Owns the shared matcher and claim tools.

## A change that isn't used: the real 0 for a dropped register argument
Branch lane24-standin, 25cd9575c9 (tools/standin.py, tools/standin_test.py). Decided by the coordinator on Dec 23: not reviewed, not merged.

- **The problem:** where a source passes a constant 0 for an argument that LTCG dropped, our compiler zeroes the register early, and that moves the instructions around it. Taking the
  `xor` out afterwards leaves them in the wrong order. A made-up constant in the source would hide this, but such a constant isn't allowed.
- **What the branch does:** match.py compiles a second copy in which exactly those zeros are a number whose setup leaves no trace when it is removed. A control copy shows that nothing else changed.
- **Why it isn't used:** it frees one function, 0x1412F9680 (with the jump-table change), and none of the 200 attempted functions that call a callee with a dropped register argument.
  The checker isn't changed for a single function, as with 0x140936AA0.
- 0x1412F9680 stays open. 0x1412F1DB0 never needed it: it is equal with the 0 as it is.
- If more functions turn up that differ only this way, the branch is ready for review.

## Another change that isn't used: a call that two paths share (tools/stackargs.py, lane 22's draft, Dec 23)
The compiler can merge the ends of two calls of one callee, so that a stack argument is stored once per path and the call exists once. The pass then finds no single store and
gives up. Lane 22's draft (project files, d2r/lane22/for-lane24/stackargs-frame-and-tail) follows every path.

- **Count, from the image:** 352 functions call one of the 67 callees with a dropped stack argument. In 11 of them a later stack argument is stored once per path. Nine are recorded without the change.
- **Open:** 0x140459040 (757 bytes, equal with the draft) and 0x140562480 (812 bytes, no source yet, calls 0x140293F90 at 0x1405625F6). Both stay open.
- The rbp part of the draft isn't finished and wasn't looked at.
