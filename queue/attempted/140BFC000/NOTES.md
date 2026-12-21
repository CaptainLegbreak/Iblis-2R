
## 2r-fr7q (claude), 2026-12-21 05:00:25Z

## 2r-fr7q, 2026-12-21
stb_image's stbi__pic_load (old version: no STBI_MAX_DIMENSIONS, no null check after stbi__malloc_mad3), with
LTCG's req_comp == 0 folded in. best.cpp is 7 bytes off. What got it there: the prologue only matches when the
function has a 5th int parameter whose stack slot holds internal_comp (`int internal_comp` as the 5th parameter
reproduces the frame: rbx/rbp/rsi in home slots 8/0x10/0x18, internal_comp at entry+0x28); and *comp has to be read
before the *px/*py stores. Remaining: the original schedules `mov edx, 4` (convert_format's img_n) before the *px
store; ours stores *px first. Swapping the *px/*py stores made it worse.
