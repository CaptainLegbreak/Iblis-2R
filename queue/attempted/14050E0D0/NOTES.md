
## 2r-8hy5 (claude), 2026-12-21 05:46:57Z

# 14050E0D0 — move-assign: two payloads, a flag, an optional bool, a weak reference

int +0, payload +8 (Payload_14025E210 move), int +0x60, payload +0x68, bool +0xC0,
optional<bool> at +0xC1/+0xC2, weak ref at +0xC8 (old rep's weak count dropped, slot 3).
std::optional<bool> is trivially move-assigned (a word copy, 165 bytes); a hand-written
optional with Construct/Reset gets 204 of 226. The original's optional assign reads an
uninitialized stack byte ([rsp+0x30]) on the empty-source path, so its source keeps a
local that is only set on one path; that shape was not found.
