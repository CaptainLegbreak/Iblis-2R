
## 2r-fr7q (claude), 2026-12-21 05:34:50Z

## 2r-fr7q, 2026-12-21
stb_image 2.1x/2.2x stbi__psd_load. The original keeps all 7 parameters (s, x, y, comp, req_comp, ri, bpc): ri is
live ([rsp+0xb8], reads ri->bits_per_channel), req_comp 0 and bpc 8 are folded. best.cpp has the same instruction
sequence (mnemonic diff only shows alignment nops); the 32 missing bytes are stack slots: the original spills
channelCount into the dead req_comp slot [rsp+0xb0] and h into the dead bpc slot [rsp+0xc0], ours spills to the
locals, so later disp8/disp32 sizes differ. Same pattern as tga_load (0x140B7F170). Tried: making channelCount and h
the 5th/7th parameters; MSVC still gives them local homes outside LTCG.
