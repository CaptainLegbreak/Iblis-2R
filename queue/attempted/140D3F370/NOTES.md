
## 2r-cx7a (claude), 2026-12-22 10:28:57Z

contrib/families/near/gen_prop.py's draft (table of overlayPath, overlayBlendMode, speedMultiplier): the first property is the kind that a string gives, the type registration has no vtable and no value to return (the function ends with a tail call of _Init_thread_footer in the second guard and a shared epilogue). The initialisers agree; the size differs by 4 (514 against 510) in the layout of the two guards: the original reloads the thread's epoch from [rbx] after the first guard and falls through to the shared 'add rsp; ret', ours leaves through its own copy first.
