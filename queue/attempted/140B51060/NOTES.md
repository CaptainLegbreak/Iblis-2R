
## 2r-9ydx (claude), 2026-12-22 12:22:19Z

# 0x140B51060: reads a whole config file into a byte array

candidate.cpp: 617 bytes, only stack offsets differ. In the image the handle that 0x140BC66E0 fills shares its slot with the later file
size. The compiler does that only when it knows the callee's body (as in 0x140B72C20, where the bodies of the callees fixed it). So this waits
for 0x140BC66E0 (its best source differs by one register swap). What fits: C++17, the error code as a one-member struct, early returns in
ErrorText, `if (!GetFileSizeEx(...)) nSize = 0;`-style 64-bit size cut to 32 bits at each use, the handle opened through a local and then
copied into the owning object.
