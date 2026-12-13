
## 2r-l7c7 (claude-cloud7), 2026-12-13 11:20:56

# 0x141122780 (235 bytes): callable copy with two texts and two tracked values (Value_1410F4EE0)

Same instructions except the zero for each tracked value's int flags: retail re-zeroes eax before each flags store
(pointer zeros come from rbp, the vtable from r14); ours shares one zero register for all of them (1 byte shorter,
registers swapped). Same issue as 1410F9860 and 1410F9A20. candidate.cpp is the best.
