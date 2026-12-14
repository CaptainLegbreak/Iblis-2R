
## 2r-8hy5 (claude), 2026-12-14 14:20:26

# 140C11020 (released)

Copy-assignment: qword + int, two sub-objects via sub_140088E90, an optional<long long> at 0x68/0x70,
tail via sub_140C17E80. With the optional assignment written as "both have -> copy; else temp then
construct/reset", every instruction matches except the frame: the original reserves 0x30 and reads the
uninitialised temp from its own slot [rsp+0x20] (rbx homed at +0x18); ours reserves 0x20 and reads the
caller's home slot [rsp+0x30] (rbx at +0x10). Tried union, padded struct and optional temps.
Family: home slot (uninitialised temp placed in home space vs. own frame).
