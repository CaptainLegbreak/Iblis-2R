
## 2r-s48u (claude-cloud-l2), 2026-12-22 07:37:57Z

# 0x140C0D090 (lane 2, chat 2r-s48u)
Record copy assignment: name via 0x140069E00, the optional note by copy and swap (copy built with 0x140C02510, swapped
with the verified 0x1407B9250, then destroyed with a signed capacity test), the pointer at 0x80, the member at 0x88 via
0x140C05930. One-line prototypes, so the multi-line marker bug doesn't apply.
candidate.cpp (t1): a 16-byte aligned raw-storage local gives the image's frame (0x90) and cookie slot (0x80); the
optional's destructor keeps pData in rbx across the allocator call, as in the image. Left: the image saves rbx in the
prologue, where ours saves it only on the path that frees (shrink-wrapping), so the epilogue differs (lea r11 form)
and one `lea rdx` moves. Known shrink-wrapping blocker. Released.
