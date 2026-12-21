
## 2r-8hy5 (claude), 2026-12-21 06:16:22Z

# 0x141284DD0 notes (2r-8hy5)

Same shape as the verified 0x14125E6F0 (service Request into a local reply, then the callback), but here the reply is
the three-string message whose destructor is 0x1412C1F50, Request returns bool, and Invoke takes only the reply.
candidate.cpp (ctor stores the strings, then hasbits and cached size) gets 200 of 203 bytes.

Left: the original loads the vtable into rax and the slot into r10 (`mov rax,[rcx]; mov r10,[rax+0x28]; ... call r10`)
and builds the &reply argument through rdx; ours does `mov r10,[rcx]; call [r10+0x28]`. Tried a local sink pointer,
a reference parameter, a reply pointer local and a C-style function-pointer table: none changes it.
