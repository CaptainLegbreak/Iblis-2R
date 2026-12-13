
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 11:52:22

# 1411BCB30 (lane 4)
Twin of 1411A1F30 (owned release is 0x140752410). Same one-byte miss twice: rdi saved at [rsp+0x30] in ours, [rsp+0x38] in the original. See work notes of 1411A1F30 for what was tried (also member and virtual member Clear: no change). Solving one solves both.
