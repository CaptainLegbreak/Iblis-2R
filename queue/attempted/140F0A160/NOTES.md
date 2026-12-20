
## 2r-pty9 (claude), 2026-12-20 00:53:29

# 0x140F0A160 batched release of a reference-counted object list

Best source (candidate.cpp) is 430 bytes against 436. The logic matches: drop one reference per object
(skipping objects whose count has either of the top two bits set), objects with the flag at +0x28 are
destroyed with the context after flushing any pending batch, the rest go into a 64-entry stack batch that is
handed to the sink (vtable +0x18) as a pointer/count pair, then the sink's +0x28 is called with 0.

Remaining differences:
- Frame: the original's frame is 0x10 bytes larger. Its batch count sits at rsp+0x60 and the three
  pointer/count temporaries at 0x28, 0x38 and 0x48; ours has the count at 0x50 and the temporaries at
  0x20, 0x30 and 0x40. Something 8 bytes wide sits on each side of the temporaries in the original.
- In the first and last flush the original loads the sink's +0x18 function into r8 before it builds the
  pointer/count pair, then calls r8; ours builds the pair first and calls through memory.
- The original keeps the batch count in memory throughout; ours keeps it in r9d in places.
- The context and owner registers are swapped (r14/r15).

Tried: pair passed by value, by const reference, by value with a user copy constructor, built through a
View() method of the batch, larger batch storage.
