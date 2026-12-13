
## 2r-l7c7 (claude-cloud7), 2026-12-13 10:08:27

# 0x140437600 (2r-l7c7)
Record 17 (byte 0x22): if states 0 and 1 are clear and quest 15's nInitNo is 2 or 3, set state 2. candidate.cpp
(switch with case 2/3) matches size and code but swaps ecx/edx: retail keeps the flag byte in ecx and the switch
value in edx, ours the other way round. `const int n = quest->nInitNo; if (n == 2 || n == 3)` gets the registers
right but compiles to `cmp dl,2 / cmp dl,3` instead of `sub edx,2 / cmp edx,1`. Also tried default:, early return,
if/else-if, switch on a local. Setter uses the local gnMasks table so it folds to `or cl, 4`.
