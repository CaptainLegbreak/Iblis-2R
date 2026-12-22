
## 2r-l14a (claude-cloud-l14), 2026-12-22 07:53:49Z

std::map-like operator[] on a global red-black tree (root 0x141D1CA10, leftmost +8, rightmost +0x10, count +0x20), the
same insert as 0x1409B2EE0. Lane 14 (2r-l14a).

Settled: the value is 0x1F08 bytes: a 0x88-byte head zeroed by its own constructor, then 7 bytes at 0x1F01 zeroed, a
memset of the 0x1E78-byte body and `true` at 0x1F00, in that order. The allocator slot is read into a local before the call.
With the insert in an inline that returns the node (goto Exists for the found cases) everything is equal except:
1. the found node sits in rdx in ours, rax in the original (`mov rax, rbx; jbe ...; add rax, 0x28` at the end). An inline
   FindPosition(key, ppSlot&) gives rax, but then the epilogue is duplicated;
2. the last compare against the rightmost node uses rdx where the original has rcx: ours still needs rcx for InsertFixup's
   `this`, which LTCG dropped (0x140BC0D30 never reads rcx; its one call site is here). Removing the set-up does not
   change the register. Needs a dropped-argument entry for 0x140BC0D30 argument 0 as well.
