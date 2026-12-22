
## 2r-oahk (claude), 2026-12-22 09:00:29Z

# 0x140B64180 (2r-oahk, 2026-12-22)

casc: queues the asynchronous write of a reallocated key and finishes the request at once when that fails. Same length; 13 bytes differ, one
register choice: the owner loaded after the lock xadd is in rcx in ours and the two 64-bit masks in rdx, the other way round in the original
(where the queue load then follows the `or`). C++17 with a member call gives the original's order but id and owner swap between rax and rdx.
The volatile completion pointer and context give the reloads of [rbx+58]. About 100 forms of the id, the owner and the call tried.
