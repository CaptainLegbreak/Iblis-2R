
## 2r-l31k (claude), 2026-12-24 03:17:23Z

candidate.cpp is instruction-for-instruction the original but for two moves of the action id's register (esi), each one or two places off:
`mov esi, edx` comes before the store of -1 to +0xB0C (original: after it), and in the epilogue the restore of rsi comes before the store to +0xB14
(original: after the rbp restore). Everything else, the jump table included, agrees.
What settled the rest: the state and the colour as locals set in both arms and stored after them; 0x1400D3980 called as a member of the registry
(edx is then set before rcx). Tried for the last two: the body or its parts in inline helpers with the id by value and by reference, the id read back
from the object, the two first stores in either order or through a helper, the string assign as a free function, an empty loop after each statement,
asmclimb 200 s.
