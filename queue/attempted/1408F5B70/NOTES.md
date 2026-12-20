
## 2r-5d28 (claude), 2026-12-20 00:09:29

# 1408F5B70

Twin of 1408F5A30 (same code with sub_1408E7130 and sub_1408F4350).

Type-erased value cast: if the stored type id equals the static type, ask the manager (op 8) for the stored signature and compare it with the static signature, then hand out the pointer (op 5); otherwise find a base-class link with sub_1405EDE80 (target type info passed by value) and run its cast at +0x18 on the pointer.

best.cpp is 216 vs 219 bytes, about 30 lines off. Settled: the result variable initialised to null (the original keeps it in rbx and builds the stored-info zero and the op numbers from it), the function pointers read into locals before the calls, the stored info as {two ints, plain name pair} zeroed field by field (gives the qword + 16-byte zero stores), and the type info passed by value (declared with an iblis: differs note). Left: the original keeps the static object in rcx and reads the id from a full qword in rax, and in the else branch re-copies the type info from the object with movups; ours swaps rax/rcx and stores the argument copy with movaps. Not moved by: a const reference, an inline by-value accessor, an explicit copy constructor, comparison order, a local for pType.
