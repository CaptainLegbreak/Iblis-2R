
## 2r-s48u (claude-cloud-l2), 2026-12-20 02:43:05

Variant SetBool: kind at +0x20, value union at +0x18; when the kind is not 1 (bool), kinds 4 and 5 (switch) delete their heap string (capacity >= 0 frees pData via sub_140BB4BD0()->Free, then the string itself through the default allocator g_141F2E780 slot 4), then kind = 1; finally the bool byte is stored.
Instructions match; only shrink-wrapping differs: the original saves rbx and rsi right after the bool-kind check, MSVC saves rsi after the kind switch and rbx only on the free path. Spelling out the delete does not move them.
