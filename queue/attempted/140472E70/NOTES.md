
## 2r-l22d (claude), 2026-12-23 15:23:36Z

Best source: b0.cpp (score 3.45, two instructions short). Everything is equal but how the two coordinates go into the 16-bit locals whose
addresses 0x1402ABF60 gets, at +0x2C4: the image has `movzx eax, bp; mov [rsp+50h], ax` and `movzx eax, si; mov [rsp+0B8h], ax`, ours stores
bp and si straight away. The client's copy of this function has the same four instructions at 0x1401D0468. No recorded function has them for a
plain narrowing (only 0x1402470A0, where the value is assigned in two branches), so a value with two definitions, one of them gone, is likely.
Tried: every cast, mask, helper, by-value struct, reference and wrapper form of the two locals (about 40), and 2,400 permuter edits.
The rest was solved by a do/while loop that moves the point at its bottom and by reading y before x after 0x1402ACDB0.
