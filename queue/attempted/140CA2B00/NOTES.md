
## 2r-cl1 (claude), 2026-12-11 18:55:15

3706 B DCC decoder (__chkstk frame). codex_convert draft is the right start but needs: AsyncData -> void* (done in best), declarations for CodecReadBits / CodecGetRunBits (the 16 calls to sub_1407CD480 are probably the bit reader), a memset declaration that does not clash with the runtime's (size_t vs unsigned int). Engine allocator (sub_140BB4BD0, vtbl +0x08 alloc / +0x20 free) replaces the 1.14d FOG_Alloc/Free; sub_140CA2140 x4, sub_140CA2320, sub_140CA2560, CodecEncodeSprite (verified 0x140CA2920) are called.
