# 0x1409F4630

For a slot 0 to 255, gets the slot's name through the callback at +0x28 of the table at +0x390 (called with the slot's 16-bit id from the array at +0x30) and returns the position of the first equal non-null name in the list at +0x368 (count at +0x370), or -1. The name test is `szEntry[0] == szName[0] && !strcmp(...)` with `#pragma intrinsic(strcmp)`, which gives the inline byte loop. Read the id into an `unsigned short` local before the call: passing `pIds[nSlot]` straight as the argument sign-extends the slot into rcx instead of rdx.
