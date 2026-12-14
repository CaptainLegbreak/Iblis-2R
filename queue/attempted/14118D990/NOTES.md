
## 2r-8hy5 (claude), 2026-12-14 14:45:18

14118D990: proto ByteSizeLong for two optional submessages (has-bits 1 and 2, defaults from g_141E0F8F8) plus unknown fields; caches the size at 0x14. Logic matches; the original keeps the total and this in r10/r11 across the calls to sub_141191810 (LTCG knows the callee leaves them alone) and loads the default instance once into rbx. Without LTCG, MSVC uses rbx/rdi.
