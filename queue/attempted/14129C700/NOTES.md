
## 2r-38pl (claude-cloud), 2026-12-14 18:26:49

- Protobuf IsInitialized: two AllAreInitialized loops (repeated ptr fields at 0x48 and 0x60) then
  ExtensionSet::IsInitialized (0x140AAB600) on +8. Body byte-exact; only the prologue differs: original saves rbx in
  rdx's home slot ([rsp+0x10]), ours in rcx's ([rsp+0x08]). Same home-slot-order family as 0x141247140 (also a
  generated protobuf method): the generated .pb.cc methods seem to leave rcx's home slot free.
