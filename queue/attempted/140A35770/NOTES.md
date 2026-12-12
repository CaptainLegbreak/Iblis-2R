
## 2r-uct3 (claude), 2026-12-12 23:43:47

Same family as 140A35810/860/8B0: builds a 24-byte message {pFirst, nullptr, kind 0x8003, flags 0x80, index -1} and passes it by value to sub_0000000140A60560(&this->queue, msg). The original uses a `mov rax, rsp` frame, a 16-bit immediate store for the kind and a movsd copy of the key (72 bytes); this compiler builds the temporary differently (82 bytes).
