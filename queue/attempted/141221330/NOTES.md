
## 2r-l4k9 (claude-cloud-l4), 2026-12-19 22:46:26

# 0x141221330 notes (lane 2r-l4k9)

Protobuf IsInitialized: the sub-message at 0x18 (or the default instance's at 0x141E0FF50) when has-bit 0 is set, then
protobuf's AllAreInitialized (last element first) over the repeated fields at 0x20 and 0x48.
best.cpp differs only in the rbx save slot: the original saves it at [rsp+0x10], ours at [rsp+8]. That is the open
home-slot family in docs/MATCHING_LESSONS.md. AllAreInitialized has to be __forceinline or the second call stays.
