
## 2r-38pl (claude-cloud), 2026-12-14 14:14:14

- Protobuf New() for a 0x38 message: two scalar qwords at 0x10/0x18 zeroed in the ctor body after sub_140713320, a 16-byte repeated field at 0x20 and CachedSize at 0x30 built by member ctors before the call (both match). Only difference: `mov rax,rdi` is scheduled between the 0x10 and 0x18 stores in the original, before both in ours. Tried store order, chained assignment, SharedCtor helper, memset (worse, uses xmm), int pairs, alternative return forms.
