
## 2r-8osc (claude), 2026-12-23 22:22:24Z

Quicksort of a weak pointer + two 8-byte fields + Vector3 + bool. The Vector3 (12 bytes, no pointer) is what gives the stack cookie; Less needs a constructor; the inserted value is taken over without clearing it. Left: the original keeps the right-equal pointer in rbx and first in rsi, ours spills the former; r13 is saved in the prologue in the original, later in ours. asmclimb with homek/wrap got from 67 to 50.
