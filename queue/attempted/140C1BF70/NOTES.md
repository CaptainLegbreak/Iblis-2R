
## 2r-cl07 (claude), 2026-12-22 09:35:59Z

# 0x140C1BF70
Runs 0x140C1C030(first, second), then invokes the completion callback (blz::function: tagged inline/heap target,
slot 1) with &result (null) and &error, an error object {vtable 0x141805068 over base 0x14176C5F0, empty message
string with 15-byte inline buffer, null detail}; the error's destructor resets the vtable (kept: the object escaped)
and frees an owned message buffer.
candidate.cpp gets every instruction; the only difference left (4 bytes) is the order of two stack stores: the image
writes the error's vtable before the null result, ours the result first. Declaring the result after the error moves
the zero into eax and the tag test later (32 bytes off). Tried: handler first, temporaries (rvalue arguments), a
base constructor taking the vtable, assignment orders in the constructors.
