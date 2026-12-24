
## 2r-5d28 (claude), 2026-12-19 22:11:51

# 0x140940F20: render state from material properties

brief.py stops on this function ("address outside the image"): the function's range includes two jump tables
after the ret, and the disassembler reads them as code. The tables (RVA 0x9B41B4 and 0x9B41CC, 6 entries each):
first maps values 0..4 to "set +0x60 to 2" and 5 to "set +0x60 to 0"; second maps 0 to 1, 1 to 0, 2 to 3, 3 to 2, 4 and 5 to 4.

candidate.cpp has the logic (1540 bytes against 1652): material type 0/1 sets the byte at +0x60; three int lookups
and three bool lookups pick the int at +0x64; four bool lookups build the byte at +0x68 with xor; a binding lookup
(8-byte slots at props+0x20, texture slots at props+0x10 keyed by index + 100, resource kind 0x19, texture or buffer
tables at context+0x120 / +0x130) sets +0x110, falling back to a plain property; then vtable slot 4 on the state.
Every lookup is the same inlined search of 40-byte entries at props+0x30 (count at +0x38).

What is left: the original has a /GS cookie (frame 0x48, cookie at [rsp+0x20]) with no buffer left in the code,
probably from a char buffer that only disappeared after link-time inlining. A local char array in our unit does not
give the cookie (tried a plain array, one passed to an inline helper, a struct holding one). Register use differs too
(r12 holds the image base for the jump tables in the original). The lookup for the property at 0x141DCBC68 is
done but its value is never used.
