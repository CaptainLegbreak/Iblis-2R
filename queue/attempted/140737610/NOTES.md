
## 2r-m19c (claude), 2026-12-22 12:28:09Z

# One byte: the SIB order of the repeated field's element load

`mov rdx, [rdx+rbx]` in the original, `[rbx+rdx]` here; the rest of the 787 bytes is equal (Message_1407372F0::MergeFrom, the
transmogrified-item message). The verified MergeFrom twins come both ways. In 0x1411DA170 one more inlined level
(`MergeFrom` calling `MergeFromBase`) turns the pair round; here it does not. No effect either: Get and the elements in every
form (reference, one-member struct, data(), helper by const reference), the loop's forms, the merge call's forms, the names of the
types and functions, the default instance's test, the unknown fields' merge as a class.
