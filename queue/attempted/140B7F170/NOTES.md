
## 2r-fr7q (claude), 2026-12-21 05:30:58Z

## 2r-fr7q, 2026-12-21
stb_image 2.1x/2.2x stbi__tga_load (old form: tga_inverted, flip inside the else branch, getn unchecked for raw rows),
req_comp/ri folded; stbi__skip and stbi__tga_read_rgb16 must be __forceinline. best.cpp has the same instruction
sequence as the original (mnemonic diff only shows padding nops); the remaining 80 bytes are stack slots: the
original keeps three spills in the parameter area ([rsp+0xc0] tga_comp, [rsp+0xe0] the offset byte, [rsp+0xe8]
tga_rgb16, i.e. the 5th and 6th parameter homes), ours keeps them in the local area, so later disp8 becomes disp32.
Tried: 6-parameter signature with unused req_comp/ri, and tga_offset/tga_rgb16 as parameters 5/6. Neither moved them.
