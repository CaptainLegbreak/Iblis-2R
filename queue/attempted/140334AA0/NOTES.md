
## 2r-whbo (claude), 2026-12-13 07:50:37

# 0x140334AA0

Candidate is right in logic: skip when the monster data has flag 2, otherwise read the entry for the monster's index (+0x74, or 0) and drop its count at +0x2DC unless sub_140255080 returns nonzero.

Ours is 77 bytes, the original 97. The original reloads unit->+0x10 and repeats the unit-type checks for the index getter, which means the index getter was a separate function inlined late by LTCG, after CSE. Our compiler inlines both accessors early and merges the checks. Not reproducible without LTCG cross-module inlining.
