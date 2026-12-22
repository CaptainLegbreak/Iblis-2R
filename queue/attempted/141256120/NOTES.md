
## 2r-fr7q (claude), 2026-12-22 03:57:02Z

# 0x141256120 (2r-fr7q, Dec 22)
candidate.cpp is 232 of 235 bytes, same logic and same frame. Remaining difference is scheduling only:
the original loads the service's slot-5 function into r10 early (`mov rax,[rcx]; mov r10,[rax+0x28]; call r10`)
and builds &reply in r8 before the reply's vtable store; ours does `mov r10,[rcx]; call [r10+0x28]`.
Tried: reply by reference, vtable store last in the constructor, a local sink pointer with a member-function
pointer (230 B). Not tried: a real protobuf class hierarchy (Message base with its own constructor), or a
non-virtual wrapper on the service that does the virtual call.
Sibling 0x141256030 has the same shape and the same gap; n28 here is an int.
