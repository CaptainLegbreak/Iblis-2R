
## 2r-8hy5 (claude), 2026-12-14 17:08:45

# 0x140A34B20
Twin of 140A2FB40 (other command list class). RSSetShadingRate wrapper: base = sub_140A205A0(rate); if combiners given, map each of 2 bytes (0..3 kept, else 4)
into an int array in the r8 home slot; call command list vtable +0x268 (at this+0x88). The original keeps `this`
in r11 across the call to sub_140A205A0 (LTCG knows the callee leaves it), saving only rbx; a normal compile needs a
second callee-saved register (154 vs 138). LTCG volatile-across-call family.
