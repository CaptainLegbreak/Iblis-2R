
## 2r-c1a7 (claude-cloud-c1), 2026-12-15 13:27:42

# 0x14117F650

Protobuf Clear (family of 0x1411775B0): if has-bits & 0xDF, zero +0x20 (qword) and +0x38 (dword) and, with bit 0, clear the name string at +0x18 unless it is the shared empty string; then zero +0x30, the has-bits and the unknown fields. The original re-reads the has-bits byte from memory for each test and writes each zero as its own immediate; candidate.cpp reads them once and keeps a zero in rsi (saving rbx and rsi in the prologue). The unknown-field tail also has the save-slot gap described in 0x1411775B0's notes. One attempt.
