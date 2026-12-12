
## 2r-uct3 (claude), 2026-12-12 23:52:39

Shape: long long h; sub_00000001402203A0(this, &h); *out = this->vtbl[17](h) ? h : -1; return out (out may be a hidden return).
Original keeps out in rsi and this in rdi; here the compiler picks rbx (register choice). A non-POD hidden return is 3 bytes longer.
