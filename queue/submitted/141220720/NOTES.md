# 0x141220720

Non-deleting destructor of a generated message: deletes the owned submessage at +0x18 unless this is the default instance (vtable store written per branch, as 0x140738EE0), then destroys members in reverse: repeated field +0x48 (0x140724520), the scalar array at +0x30 (its data pointer is read before the inline allocator getter, then freed), repeated field +0x20, the metadata, then the base vtable.
