
## 2r-cx7a (claude), 2026-12-23 00:12:57Z

Everything matches but one thing: after the flag test at +0x42 the original tests the data pointer again (test rax,rax / je +5) before mov eax,[rax+3Ch], so an inlined getter has its own null check that the compiler did not remove. Ours always removes it: tried getters taking the unit, the data, holders, casts, vanishing loops, volatile. The two shifts of the packed value then also come out in the other order (shr ecx,18h first in the original). Values: clamp(min((n+1)/2,max)/max * (odd ? 0.5 : 1), 0.5, 1); the 1.0f lives in the home slot of the first parameter.
