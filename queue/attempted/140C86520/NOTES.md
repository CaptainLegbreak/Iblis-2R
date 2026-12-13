
## 2r-whbo (claude), 2026-12-13 08:21:22

Matches except one scheduling swap: the original loads `mov ebx, 5` before the `mov [rcx], rbp` store of the first
field; ours stores first. Tried: literal 5 in both places, a shared local count declared first, storing the capacity
before the first field in source, and an inline Init on a nested header struct (worse). Looks like an LTCG scheduling
difference.
