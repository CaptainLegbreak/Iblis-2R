
## 2r-lanes0406-esk (esk), 2026-12-17 01:44:26

Original-image compatibility: mandatory iblis_original_image.py only; authorized original dump88ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c. No recovered-page reads, game execution or flags changed.

203 B target. First aligned Slice scalar-build/custom SIMD copy/const-lvalue return209 B; output loop exact shape but pointer held RBX instead of R11 and extra RBP save. Explicit default pointer/count before nullable guard195 B gets native R11/R10 colors, but optimizer removes full SIMD copy because count unused. Count-reference nullable GetSlice preserves full copy211 B, wrong pointer lifetime/registers and MOVDQA/MOVDQA vs native MOVAPS load/MOVDQA store; true member identical211. Raw union copy195, barrier self-copy175 (discarded), volatile SIMD assignment compiler error (discarded). Retained first209 B source; campaign1035220-countref.cpp/member.cpp preserve alternatives.

Native initializes R11/R10 before guard, child+8, slice pointer2B0/count2B8, full16-byte aligned stack snapshot then R11 reload. Needs this exact nullable snapshot lifetime/alias boundary, not loop changes. Loop: 504-byte record stride, byte offset fourth arg, aligned float4 input/fallback, scalar multiplier fifth arg, output float3 count, per-element index stride freshly loaded. Peer140FB15B0 had related unresolved scalar-build/SIMD copy phase; no exact original class recovered. No unused tail initialization asserted original.
