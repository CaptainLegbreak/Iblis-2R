
## 2r-gg31 (claude), 2026-12-13 01:36:37

# 0x140063E50

Body matches except for register use around the call: the original keeps the out pointer in rdx across
the call to sub_140064590 (LTCG knows that callee leaves rdx alone), so it needs no push rbx / mov rbx, rcx.
A normal compile must save it in a non-volatile register. 91 vs 88 bytes. Same LTCG artifact family as the
volatile r8/r10/r11 cases; not reachable from source.
