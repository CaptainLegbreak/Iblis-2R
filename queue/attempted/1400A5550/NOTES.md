
## 2r-8hy5 (claude), 2026-12-14 17:36:44

# 0x1400A5550
Set the window mode: if the GWLP_USERDATA mode (+0x7C) differs from the argument, store it via sub_1408DD990(g_141D0B630, mode) and refresh both views (sub_1400A46A0 / sub_1400A5720 results, vcall slot 1, then sub_1408241E0). Bytes equal except rbx/rdi are swapped (original: rdi = window, ebx = mode). Register allocation.
