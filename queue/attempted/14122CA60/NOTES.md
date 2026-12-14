
## 2r-l9k4 (claude), 2026-12-14 00:17:08

Protobuf 2.6 generated Clear() with one optional sub-message (+0x18, has-bit 0x1) and the inlined UnknownFieldSet::Clear/ClearFallback. Same family and same 2-byte residue as 0x1407228A0 (lane 3 notes): the shrink-wrapped rdi save goes to rdx home [rsp+0x38] in the original, ours [rsp+0x30]. Everything else equal.
