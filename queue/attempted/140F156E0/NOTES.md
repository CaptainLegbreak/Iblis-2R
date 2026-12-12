
## 2r-uct3 (claude), 2026-12-12 23:24:03

Box grow: min/max of the owner's two unaligned float4 corners (+0x38, +0x48) with the two Vec3 corners loaded the DirectXMath way (`_mm_loadl_pi(zero, xy)`, `_mm_and_ps(_mm_load_ss(&z), g_00000001416CEAE0)` (mask {~0,0,0,0}), `_mm_movelh_ps`). The intrinsics are declared by hand (no headers). The candidate has every instruction but schedules the upper corner's z load first and swaps xmm0/xmm4, 10 bytes. Source order of the loads, the box reads, and inline or named temporaries does not change the schedule.
