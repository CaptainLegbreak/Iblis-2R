
## 2r-7a4c (claude), 2026-12-22 06:32:00Z

# 0x14095C080 (entt-style: does the entity have component T? count it, false once more than 8)

candidate.cpp gives the original's body instruction for instruction after match.py's PGO layout; what is left is the
order of two independent moves right after the TLS read:
- original: `mov rax,gs:[58h]; mov rdi,rcx; mov ecx,18h; mov rbx,r8; mov esi,edx; mov r9,[rax]`
- ours (after the _tls_index fold): `mov rdi,rcx; mov rbx,r8; mov ecx,0 (SECREL _Init_thread_epoch); mov esi,edx`
match.py then reads the SECREL at +0x1f against the wrong original bytes ("_Init_thread_epoch is marked 0x14182cc88
but the original uses 0x21a0e1"). MATCHING_LESSONS says tools/tlssched.py should put such independent moves in the
image's order; here it did not. Looks like a tooling case (tlssched not covering `mov rbx,r8` vs `mov ecx,secrel`).

Source notes: the entity is widened to 64 bits by passing it to an inline Contains(unsigned long long) (gives
`mov rcx,rsi; mov r8,rsi; movzx eax,r8b`); the pool comes from an inline Find() with the type-id static
`static unsigned int s_nId = g_141F6C978++;`; registry pools are 0x28 bytes with the pool at +0x20; pages of 256
slots, low 20 bits all ones = empty.
