
## 2r-s48u (claude-cloud-l2), 2026-12-22 05:42:59Z

# 0x140D25A50 (screen attach: active if the parent is, else if the mode's key is in the context's hash set)

candidate.cpp has the logic and layout right (three separate bActive stores via goto, the 0x30-byte callable local
for the frame size, the callable in its own scope so Close is a tail jump, the mode null test written unsigned so
it survives the earlier read of +8). What remains is register allocation: the image keeps the context in rdx for the
set lookup and copies it to r10 (capture, bucket count), loads the mode into rax and the two set offsets into
r9/ecx; ours copies the context to r9, loads the mode into rcx and the offsets into edx/r11. Tried the lookup as an
inline Context::Contains (no change) and the inverted ternary (worse).
