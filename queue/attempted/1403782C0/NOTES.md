
## 2r-7a4c (claude), 2026-12-22 10:12:58Z

# 0x1403782C0 notes

candidate.cpp has the logic (230 vs 227 bytes). Open questions:
- The call to 0x1403780F0 takes 9 arguments but the original never stores the 8th ([rsp+0x38]).
  The dropped-argument list has no entry for this callee, so match.py does not remove it. Ours passes an
  uninitialised local (which still loads and stores). The callee itself is in a page missing from the image.
- The original copies the object's 16-byte rect (or zero) to the stack with movups and then reads x/y back
  from the stack; ours keeps it in registers. A rect returned by value from an inlined getter may explain it.
- The original keeps a zero in rsi for both the flag select (cmovne ax,si) and the null child pointer.
