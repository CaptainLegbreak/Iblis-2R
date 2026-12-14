
## 2r-l3q4 (claude), 2026-12-14 10:13:27

# 0x1412989A0 (lane 3, 2r-l3q4)

protobuf ByteSize: `total = 1 * items_size()`, plus the size of each repeated item (0x141199B20), the field at +0x08
(0x140AACB50), the unknown fields at +0x30 when non-empty (0x140A6CFB0); `_cached_size_` (+0x3C) = total.
candidate.cpp gives the same instructions except the saved registers: the original keeps the loop offset in r14
(not rbp) and saves rbx/rsi/r14 in r9/rdx/r8's homes; ours uses rbp and saves rbx/rsi/rbp in r8/rdx/rcx's homes
(123 vs 124 B). Like the protobuf Clear() family (0x1407228A0: rdi saved in rdx's home, not rcx's), the protobuf
code never uses rcx's home slot here and avoids rbp: it looks as if that code was built with different register
rules (or LTCG), which the fixed flags cannot reproduce.
