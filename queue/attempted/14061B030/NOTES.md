
## 2r-6yyw (claude), 2026-12-22 12:24:25Z

# 0x14061B030

operator[] of a string-view-keyed hash map with a bool value (sibling of the verified 0x140085D60): lazy buckets
(0x140086D30), hash 0x140064860, inline find-before (as 0x140086090), insert {next, key, false}, inline grow check
(as 0x140086120). candidate.cpp is 3 bytes off: only the operand order of the bucket mask, `and rcx, rax` in ours
against the original's `and rax, rcx` (the index then lives in rax). The key's data and size must be read into
locals before the hash call. Tried member and free-function forms, a hash local, `&=`, pointer arithmetic.
