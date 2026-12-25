
## 2r-l34k (claude), 2026-12-25 01:11:27Z

Two registers are swapped, the rest is equal: the base id is in esi and pArgs in rdi in the original, the other way round here.
The kinds have to be a switch on the short (movsx ecx,si; sub ecx,0EBh; je; cmp ecx,3). 600 combinations of the forms of the base id
getter, the distance test, the count and the life test change nothing. 0x14045CE80 (matched) is the same function for kind 310; there the
id's register is used again for the distance.
