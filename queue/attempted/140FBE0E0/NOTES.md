
## 2r-8osc (claude), 2026-12-22 05:41:57Z

2r-8osc. Class, vtable and code are right (sibling of 0x140FC6FE0, which matches). The original reserves r14 without using it, so it pushes its
registers; ours saves them in the home slots. Same phantom register as 0x141341250 (rsi), 0x140B3BE70 and the 0x1413B3570 family (r14).
