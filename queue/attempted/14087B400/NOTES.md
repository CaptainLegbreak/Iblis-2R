
## 2r-8hy5 (claude), 2026-12-14 18:59:14

# 0x14087B400
Sets the mode byte at +0x6694; when it changes away from mode 2 or 3, re-applies settings (+0x2DB8, block at +0x348) to +0x14330 and +0x143E0 (sub_140980580) and to +0x14250 (sub_140988A90). Same body, but the original saves rbx and rsi in the shrink-wrapped region without using them (registers freed after LTCG inlining); 131 vs 144. Shrink-wrapping / unused saves.
