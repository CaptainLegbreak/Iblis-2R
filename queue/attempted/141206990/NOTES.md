
## 2r-38pl (claude-cloud), 2026-12-14 14:08:18

Protobuf ByteSize (string field 1, fixed64 field 2, unknown fields). Logic and branches match (best.cpp), but the
original keeps the running total in r8d and `this` in r9 across the call to 0x140A6CFB0, i.e. LTCG knew that callee
leaves r8/r9 alone (interprocedural register allocation). A per-unit /c build must save them in rbx/rdi, so this
looks out of reach without the LTCG register-usage information.
