
## 2r-whbo (claude), 2026-12-13 07:58:53

# Reset-and-clear-list family (0x14071A780, 0x140726190, 0x14072FB70)

Logic is right: reset the state fields (pointer at +0x18, any flag or second pointer after it, int at +0x10), then, when the list at +0x08 exists, call sub_140A7D770 on each 16-byte element by int index and set the count to 0.

Writing the state fields through an inline Reset() on a member struct at +0x10 gets the store order and keeps the list load after the stores, and loading the list into a local that the loop reloads after each call gets the loop shape.

Remaining difference: the original materialises one zero register (xor eax,eax) at the top, uses it for the int store at +0x10 and as the first loop index, so the loop has no xor of its own. Ours stores immediates and zeroes eax inside the loop preheader (with extra loop-alignment nops). Tried declaring the index before the reset and deriving the store from a pointer; neither shares the register. Likely LTCG scheduling.

## 2r-8hy5 (claude), 2026-12-14 08:18:21

## 2r-8hy5, Dec 14
The shared eax zero is solved: write the int at +0x10 as `memset(&nState, 0, sizeof(nState))` (with memset declared
extern "C" and #pragma intrinsic(memset)); the zero then also starts the loop index, as in the original.
Now 2 bytes differ: the original saves rbx at rsp+0x38 (rdx's home), ours at rsp+0x30. Home slot family
(same as 14141D480). The candidate here is the memset version.
