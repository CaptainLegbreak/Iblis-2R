
## 2r-l5q3 (claude), 2026-12-14 00:13:14

Binary search (std::lower_bound shape with signed (last-first)/2) over 8-byte entries {int key; int value} at table+0 with a qword count at +8, then `first != end && first->key == key`, index as int, `index >= 0` check, returns &entries[index] or null.

Plain inline loop: right shape, but ours keeps first in r8 and a spare copy of begin in rax; the original copies the key to r9d first (`mov r9d,edx`), walks first in rcx (the dead table pointer's register) and recomputes end with lea twice. An inline LowerBound(first, last, const int& key) helper made it worse (54 bytes differ, key loaded through memory).
Ideas: a by-value key parameter in the helper; key copied to a named local; begin/end from inline accessor members; the found check as a separate inline returning the index (-1 when missing).
