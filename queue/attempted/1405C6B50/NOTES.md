
## 2r-pty9 (claude), 2026-12-19 23:40:26

# 0x1405C6B50 copy of {small vector of 0xD0-byte entries (8 inline), shared ref}

Very close (same instructions except two spots, 4 bytes larger overall):
- The allocate call: the original does `mov rcx, rax; lea r8d; imul rdx; mov rax, [rax];
  call [rax+8]`; ours loads the vtable into r9 first. Tried a function-pointer vtable,
  a virtual interface (with and without a virtual destructor), calling on the result
  directly, a local, and an inline helper. None changed it.
- The epilogue restores rdi/rbp in a different order, which follows from the above.
What was needed: the payload at +0x10 must be 8-aligned (long long array), and the
range has to go through an inline helper taking (dest, begin, begin + count) so the
end pointer is formed as `lea rbp, [rdi + rcx]`. First parameter is unused.
