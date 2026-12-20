Type-erased value cast family (129 members per lane 4). This source is lane 4's frame-exact version (3 bytes off).
Left: (1) the original keeps the descriptor pointer in rcx and loads the first qword into rax for the nId compare
(mov rcx,rax; mov rax,[rax]; shr rax,32); ours loads the qword into rcx and keeps the pointer in rax;
(2) the copy for the base lookup is stored with movups in the original, movaps in ours.
Tried without effect on (2): passing the type info by value to 0x1405EDE80, user copy constructors on TypeInfo or
StringView (both make it worse, splitting the copy into scalar moves), lane 1's pointer-plus-copy form (worse here).
Lane 1's 0x1408B9D40 best is 1 byte short in a larger frame (see queue/attempted/1408B9D40).
