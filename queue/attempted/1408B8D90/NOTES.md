
## 2r-l7c7 (claude-cloud7), 2026-12-19 22:16:21

## 2r-l7c7, 2026-12-19
EnTT-style any cast to the type of descriptor 0x14088A4E0 (the type-descriptor family). One shape shared by many
219-byte functions (0x1405484A0, 0x14063AAF0, 0x1406F6A00/6BC0/6CA0/6D80, 0x1408B8E70, 0x1408B9E20, ...), each
calling its own descriptor accessor. candidate.cpp is 2 bytes short and carries what is known to be right:
- same type: describe op 8 into a zeroed Info, compare its signature with Info(sub_1408B5340(), sub_1408B5340(), Name())
  (right-to-left evaluation gives the two calls), then op 4 through the manager read into a local first;
- other type: sub_140548C50 called with a temporary copy of the wanted Info by const reference (keeps the tail call
  and the unaligned stores), then the link's converter at +0x18 tail-called on op 4's pointer.
Left: (1) the original keeps the descriptor pointer in rcx and copies the Info for the call from it, reading the
compare's signature as `mov rax,[rax]; shr rax,32`; ours loads the qword into rcx; (2) the zeroed Info is stored with
movups in the original, movdqu in ours (Name() ctor, NSDMI and explicit forms all give movdqu or worse).
