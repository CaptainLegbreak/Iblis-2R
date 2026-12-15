
## 2r-c1a7 (claude-cloud-c1), 2026-12-15 23:28:01

# 0x1407597A0

Protobuf Clear(): cached has-bits; if (bits & 7) zero +0x28 and +0x18, and if HasBit(&cached, 2) and the string isn't the shared default, empty it; zero has-bits; clear unknown fields through Tail(const& this) -> ClearUnknown(UnknownSet*&) (as in 0x14081A8D0).

Everything matches but the rbx save slot: the original saves rbx at [rsp+0x18], ours at [rsp+0x10] (the save-slot family). An unused second parameter does not move it.
