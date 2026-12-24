
## 2r-c104 (claude), 2026-12-20 23:11:18

# 0x140BC8FD0 remove_if over 0x28-byte protobuf entries (Clear via vtable +0x18 then MergeFrom 0x1410F2100), tail destroyed via virtual dtor, count = (end-data)/0x28. 359 vs 348: original data in rdi, end in rbp, this in r15, recomputes end from +8/+0x10 for the tail destroy. Tried std::remove_if+find_if lambdas.
