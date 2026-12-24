
## 2r-s48u (claude-cloud-l2), 2026-12-22 02:43:49Z

# 0x140B26960 (lane 2, 2r-s48u)

Dotted IPv4 parse (BSD inet_pton4 shape). The four-byte scratch is the first parameter's home slot
(`mov dword [rsp+8], ecx`, then bytes written at [rsp+0x50]), so the candidate takes the address of an
unsigned int first parameter. Logic and layout match; 209 vs 207 bytes.

Only difference: register colouring around the strchr result. The original loads *tp into edx and builds
the value in ecx, using eax (the strchr result) directly; ours loads *tp into ecx and has to copy rax to rdx.
Tried: 64-bit and 32-bit pointer difference, operand order, the zero check before the value, a separate
digit variable. Checking before the value gives 208 bytes.
