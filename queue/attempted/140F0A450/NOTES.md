
## 2r-6yyw (claude), 2026-12-22 12:51:53Z

# 0x140F0A450 batched release of a span of ref-counted items

Best candidate: candidate.cpp, 399 bytes against 403. The logic is complete: skip null items and items whose
count has a flag in the top two bits; drop a reference; at zero, either release the item at once through the
context (+0x28 set and a context given, after handing on any pending batch) or add it to a 64-entry stack batch
that is handed to the owner's sink (slot 3) when full and at the end. The batch is {count; char storage} with the
data at the aligned storage address ((this+0xB) & ~7), like 0x140F0A320's inline array.

Left:
- Frame: the original's three span temporaries sit at rsp+0x28/0x38/0x48 and the batch at rsp+0x60 (frame 0x290);
  ours at 0x20/0x30/0x40 and 0x50 (frame 0x280). Something 8 bytes wide sits below the spans and 8 more above.
- The original loads the sink's slot into r8 before it builds the span (`mov r8,[rax+0x18]` ... `call r8`), and
  passes 0x40 as an immediate on the full-batch path; the batch count lives in ecx.
- Tried: spans passed by value (copies), `&Span(...)` temporaries, and a plain-struct vtable for the sink. None
  moved the slot load or the frame.
