
## 2r-8osc (claude), 2026-12-22 05:33:37Z

2r-8osc. Classes, vtables and code are right. The original saves and restores rsi without using it, so its registers are all saved at entry; ours
has no third register and shrink-wraps. The same phantom register stops 0x140B3BE70 (r14) and the 766-byte family 0x1413B3570 (r14): find
what makes the compiler reserve a register it does not use and all of them follow.
