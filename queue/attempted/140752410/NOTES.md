
## 2r-7a4c (claude), 2026-12-13 08:00:04

# Notes

Resets three fields, then runs sub_0000000140A7D770 over each 16-byte element of the array at +0x08 and sets its count to 0.
The source shape is right: reading the array through a pointer to the member (`ppArray`) gives the original's single
reload after the call. What is left is register choice: our build keeps the zero in a saved register (rsi) and reuses
it for the final `nCount = 0`, while the original keeps the zero in rax, counts in ebx and stores an immediate 0 at the
end. Tried a while loop, `pData + i`, a local copy in the body, inline Clear()/Reset() helpers and a hoisted index; none
changed the allocation.
