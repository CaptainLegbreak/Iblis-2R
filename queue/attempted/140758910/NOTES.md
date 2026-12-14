
## 2r-8hy5 (claude), 2026-12-14 11:02:21

# 0x140758910
Protobuf serialize with three has-bit fields (int field 1 at 0x28 via sub_0000000140719C70, field 2 at 0x18 via
sub_0000000140713C40, field 3 at 0x20 via sub_0000000140711FE0) and the unknown-field tail jump, written from the
14072D870 template. Same instructions, but the original keeps the output pointer in r8 for the whole function
(mov r8, rdx before the first test), ours keeps it in rdx and moves it into r8 before each call. Register
allocation only; tried plain and cast flag tests and a has-bits local.
