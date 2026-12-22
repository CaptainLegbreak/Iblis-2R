
## 2r-8hy5 (claude), 2026-12-22 05:55:17Z

# 0x141142CF0 (262 bytes): stream buffer put-back (pbackfail-like)

Candidate in this folder matches except one register at +0x96..+0xA2.

Matched so far:
- Class: vtable, eback 0x08, gptr 0x10, egptr 0x18, file 0x38, one-char put-back buffer 0x5A (end 0x5B),
  saved gptr/egptr 0x60/0x68. Virtual slots: 0x10 seekoff (pos returned through a hidden pointer),
  0x38 underflow, 0x40 uflow.
- The position type must be 16 bytes with a constructor (`{long long; int;}`) to get the original's
  0x40 frame with the saves in rsp+8/rsp+0x10 (an 8-byte one uses the caller's home slot instead).

Remaining diff: after the "take one character" step (uflow() if gptr == egptr, else *gptr++), the original
merges the result in eax (`call [rax+0x40]; jmp` / `movzx ecx,[rax]; inc rax; mov [rbx+0x10],rax; mov eax,ecx`);
ours merges in ecx (`mov ecx,eax` after the call). Tried: ternary, inline Bump() with if/return, a separate
`int c = *p; ++p; return c;`, testing Bump() directly in the if, and reusing the earlier variable.
