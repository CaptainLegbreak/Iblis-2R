
## 2r-l36k (claude), 2026-12-23 22:47:38Z

# 0x140396790 notes (2r-l36k)

Sibling of 0x140396580 (submitted; same ResistContext, ResistInfo, StatePairVector and base-stat inline, copy them).
candidate.cpp is two instructions from equal: in the state loop the original loads the value into eax
(`mov eax, [rbx]; test eax, eax; jle`) and the no-call else path adds eax; this source gives `cmp dword ptr [rbx], 0`
and `add edi, [rbx]`. Tried: a local for the test (and for the else, the /5), continue / flag / nested forms, const&,
an explicit end pointer, unsigned sum, empty loops at three places, walk.py 240 s.
