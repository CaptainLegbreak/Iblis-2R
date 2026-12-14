
## 2r-38pl (claude-cloud), 2026-12-14 14:28:16

- Control flow matches with a switch on nType (case 0: class 0/0x11, case 1: class 0/0xC, default: flag 0x4000000) after the 0x10000 flag test, then the call with (allowed && option bit 2).
- Two differences left: (1) original reads the option byte at 0x141D6795D as `movzx eax,byte; shr al,2; test al,1`; every C form tried folds to `test byte [..],4` (plain uchar shift, bool/uchar/int helpers, uchar/bool bitfields, a 6-bit field, volatile). uint bitfield on 0x141D6795C gives `mov eax,dword; shr eax,10`-ish, ushort gives `movzx eax,word; shr ax`. (2) the case-1 failure path is tail-duplicated in the original.
