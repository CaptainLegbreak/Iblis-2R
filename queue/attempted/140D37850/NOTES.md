
## 2r-8hy5 (claude), 2026-12-14 06:17:37

# 0x140D37850

Key equality: two u64 ids at +0/+8, then a name pointer at +0x10 with a has-name byte at +0x18. Equal when the ids
and has-name flags match and either the flag is clear, or both names are null, or the names compare equal with an
inlined byte loop. The right side's name is treated as null when its pointer is null or its flag is clear.

The original keeps redundant tests (it re-tests the right flag after it is known equal to the left one, and keeps a
path that compares against a null pointer), and orders the flag loads right-then-left. Our build folds those paths
away and comes out shorter. Tried a getter on both sides and an explicit null-handling form. Looks like LTCG/PGO
layout of an inlined comparer; leaving it for the owner.
