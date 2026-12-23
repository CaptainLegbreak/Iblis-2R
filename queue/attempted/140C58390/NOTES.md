
## 2r-8osc (claude), 2026-12-23 21:11:45Z

The quicksort template over 58h-byte protobuf messages. 4 bytes: the original saves r13 in the home slot of r9 (rsp+0F8h) and its frame is 10h smaller. Our /GS
frame keeps the homes free. Tried: the comparison as class, bool, copy, unused; the message without arrays (then no cookie). asmclimb 850 tries.
