
## 2r-whbo (claude), 2026-12-12 07:24:08

Parked: an inlined copy constructor into the return slot (base vtable 0x141717B20, 24 bytes copied from src+8 with
movups + movsd, then the derived vtable), returning pDst. Same as 0x14059B550: with explicit vtable stores our scheduler
puts the derived-vtable store before the last movsd store; a real class pair with an implicit copy constructor drops the
base-vtable store entirely (LTCG kept it). No vftable symbols can be marked here.
