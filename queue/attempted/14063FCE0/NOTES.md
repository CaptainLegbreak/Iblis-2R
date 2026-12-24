
## 2r-8osc (claude), 2026-12-23 19:54:23Z

Makes item widgets until they cover the list, then hides them. Right size (975); 17 instructions off, in three places:
(1) the comparison uses xmm3 and xmm4 where ours has xmm0 and xmm1; (2) the last item's width and top are in edx and ecx, ours the other way
round (with nX and nWidth in locals and one SetPosition per arm they are right, but then `lea eax,[r8+rdx]` replaces `add r8d,edx`);
(3) at +0x274 the capacity's bitfield store starts from the new value (`mov rax,rbx; xor rax,r10`), ours from the old one.
Written plainly otherwise: std:c++17 for the allocator call, IsFilled with one return per arm, the first orientation test as a function with
two returns, an empty loop at the head of the loop's body.
