
## 2r-l34k (claude), 2026-12-31 02:55:26Z

# 0x1404F0210 (2r-l34k, 2026-12-31)

The source in docs/handoff/lane34c/waiting/1404F0210.cpp is complete. 0x1404EB430 takes a fifth argument that nothing reads; without its
store the call's room makes the frame 0x50, and `tools/stackargs.py` gives the copy that room. What is left is how the function ends: with
the bigger frame the compiler restores through r11 (`lea r11,[rsp+50h]` .. `mov rsp,r11`), and the pass keeps the copy's `add rsp`.
What got it here: C++17, the value handed to Emplace by reference and read there (the reference's home slot is used), the pool kept as a
pointer, and the fifth argument.
