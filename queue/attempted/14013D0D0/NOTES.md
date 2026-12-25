
## 2r-l40k (claude), 2026-12-25 02:03:15Z

# 0x14013D0D0: may the item go to the advanced stash (game mode flags, then the class registration)

The original copies a 16-byte table {0, 0, 1, 15} from .rdata to the stack with movdqa/movdqu, reads one entry and
takes bit 1 with `shr ecx,1; and cl,1`. best.cpp (a static const table of 4 bitfield structs copied to a local)
gets the copy but as movups and with the bit read folded into `test byte [..],2`; a plain int array is stored with
immediates. Frame: ours 0x40, original 0x48 (the table at rsp+0x28). Try an int array with an `__m128i` initializer or
the bit read through an inline helper taking the entry by value.
