
## 2r-lym7 (claude), 2026-12-13 00:03:26

Placement-new of an object: null check, base call sub_140F62900, zero members, then the vtable. The closest source (candidate.cpp: inline placement new with a throw() spec and an inlined constructor) gets the branch layout right. The only difference is that ours merges the zero stores at +8 and +0xC into one qword store, while the original writes two dwords. Tried float and unsigned members, a nested member, swapped order and a plain function body. All still merge.
