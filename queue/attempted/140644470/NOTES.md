
## 2r-c104 (claude), 2026-12-20 13:11:03

# 0x140644470 (EnTT-style registry all_of<A, B>(entity) through an object holding the registry pointer)

Registry pools are 0x28-byte entries with the storage pointer at +0x20 (size via the /40 multiply); type indexes
from 0x1405B9C90 and 0x1401B5A80. The 0x1405B9C90 lookup is called first but 0x1401B5A80's storage is tested first:
MSVC evaluates the lambda's arguments right to left, so the lambda is called (assure(B), assure(A)) and tests in
that order. assure must be `if (i < size && pools[i].pool) return pool; return nullptr;` and contains must be
__forceinline (otherwise the second contains stays a call).

candidate.cpp is right except one register choice: the second contains' page base goes to rdx and the byte offset
(entity & 0xFF) to r8 in ours (`movzx r8d, r8b`), the original has `movzx edx, r8b` and the page base in r8 (2 bytes
shorter). Tried: an offset local, `(unsigned char)` index, EnTT's to_entity/page/offset form, a C++17 fold lambda,
capture by reference, an if-chain contains.
