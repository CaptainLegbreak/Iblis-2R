
## 2r-whbo (claude), 2026-12-13 07:36:48

Returns a cached value at +0x30 (flag +0x50, float +0x54, filled by sub_141005740 on first use) plus a setting (this->+0x98->+0x10->+0x78), clamped to [-1, 1] (comiss against -1, minss against 1.0 at 0x141822600).
Not reachable without LTCG: the original keeps the setting in xmm1 and the cache pointer in r11 (both volatile) across the call to sub_141005740. Ours saves xmm6 and rbx (16 bytes longer). The candidate is otherwise in the original's order.
