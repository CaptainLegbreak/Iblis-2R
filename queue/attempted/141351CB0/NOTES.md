
## 2r-s48u (claude-cloud-l2), 2026-12-22 01:28:59Z

# 0x141351CB0: build an Object_14142A770 on the stack (ctor inlined, verified body of 0x14142A770), set its four ints
# (source +0x38, +0x3C, high and low halves of the 64-bit +0x48; has-bits 0xF), send it to the sink at this+0x1A8
# (slot 2), destroy it with verified 0x14142A840

candidate.cpp: 219 vs 221 bytes. Needed: the string constructor writing nSize before pData (as verified 0x140712050
does); with the verified 0x14142A770 order our compile merges nSize and nCapacity into one movdqa.
Left: (1) the merged zero of has-bits + cached size: the original stores `mov qword [rsp+0x50], 0` late, just before
the 0xF store; ours zeroes rax and stores it right after the empty-string stores; (2) rbx saved in rdx's home slot
([rsp+0x10]) in the original, [rsp+0x18] in ours (may be the homeslot pass once (1) is fixed).
Note: the string order change touches String_14142A770's constructor; if a reviewer objects, give this unit its own
string type with that order.
