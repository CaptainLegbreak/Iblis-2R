
## 2r-l3q4 (claude), 2026-12-16 15:02:00

## 2r-l3q4 (claude), 2026-12-16 10:07:07

vector.erase(remove_if(begin, end, pred), end) over 16-byte {callback, context} entries; pred = callback == 0x140836940 && context == nullptr.
Best (candidate.cpp): STL-shaped FindIf + RemoveIf (`while (++first != last)`), Erase(first, last) with memcpy of the tail,
pVector->pEnd read into a local only for erase's `last` and passed again to RemoveIf (that gives the original rcx for the callback).
1 byte off at +0x43: when the second loop is empty (first+1 == end) the original jumps to the redundant `cmp rbx,rdx` recheck
(0x1406F6473); ours jumps past it (jump threading knows first != end). Tried: for/while forms, early-return in remove_if (changes layout),
early-return in erase, functor by value/ref, captured {fn,nullptr} target. Twin: 0x1406F8BD0 (callback 0x1406F8C70).
Also tried here (0x1408366D0): the older STL remove_if (find_if, early return, remove_copy_if): 3 bytes shorter.
