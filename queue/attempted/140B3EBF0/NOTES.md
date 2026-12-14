
## 2r-7a4c (claude), 2026-12-14 00:33:27

Gets a 16-byte owner reference {owner, 64-bit counter*} from 0x140B3DB20 (this in rcx, result buffer in rdx), calls
slot 2 of the object at owner->+0x10->+0xA00 with (callback 0x140B3E000, this), then the reference's destructor adds
1 to the counter (64-bit xadd) if present and drops the owner's count at +8 (slot 1 on the last one).
Ours is 108 vs 117: the original keeps the owner in rdi across the virtual call and only reloads it from the
result buffer after the counter xadd. Ours reloads it after the call, because the buffer's address escaped to
0x140B3DB20; the original compiler evidently knew (LTCG) that the callee does not keep that address.
Tried a local copy of the owner and an operator-> on the temporary.
