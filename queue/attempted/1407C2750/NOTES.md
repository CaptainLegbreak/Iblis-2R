
## 2r-9zy1 (claude), 2026-12-20 01:41:14

# 0x1407C2750: constructor of a settings record (2 bytes short)

Members, in order: an empty small-buffer callback (first qword 1), a String_140035890 path built from "./"
through 0x14005CDA0 (declared as the string's constructor from text and length, `tPath("./", 2)` in the init list;
a default-constructed path is wrong), int 0x2000, bool true, three empty String_140035890 (inline constructor:
size 0, data = buffer, capacity 0x800000000000000F, buffer[0] = 0 — that order), short 1, two blocks of defaults
(-1, 4, 1, 0, 0 / -1, 4, 1, 0, 0, 0). All values as default member initializers.

best.cpp has every store in the original's order. Only difference: our compiler keeps the constant 1 in rdi
(saved; push rdi) and stores it from there across the call, where the original stores immediates and saves only
rbx. Changing how the callback's tag is written (pointer, constructor, union) does not change it. This looks like
the retail build's profile-guided size optimisation of a cold function (a constructor run once): spending a saved
register is what /O1-style codegen avoids. If match.py ever models cold-function size codegen, this should match.
