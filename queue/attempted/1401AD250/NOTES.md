
## 2r-l7c7 (claude-cloud7), 2026-12-20 02:29:05

# 0x1401AD250: sound instance update (volume settings, distance falloff, pan, pitch)

Candidate logic is complete (1631 vs 1672 bytes) and every branch is accounted for:
- sounds.txt record via the 0x138-byte table at tables+0x518/0x520 with the +0xBB alternate-id remap (same inline as 0x1401ABF00); music sounds (flag byte +0xB0 & 8) scaled by the "Music Volume" setting (0x140170370 -> 0x140823E40) / 100; master volume g_14198C3CC unless 0x1401ABF00 or flags +0xAF & 4 / & 0x10; sound volume g_14198C6BC unless +0xB0 & 4.
- Early return (no stores) when not forced and volume, pitch, the channel's current level (fVolume*255 under its lock) and the 12-byte position all match.
- Positioned sounds (nFlags == 0): falloff range from g_141E28F60[record +0x9E, default 1] (count g_141E28F68), 2D distance of the unscaled position, then 3D length of the scaled position capped at 100, attenuation powf(10, log2(len/2)*6/20), pan (x*127/(scale*400)+128), both clamped 0..255; pan written to channel +0x28 with the changed flag.
- Then 0x14064DD50 (position) when nFlags & 2, pitch to channel +0x48, level via 0x14064DC60, and the position/volume/pitch stored back.

Remaining differences are scheduling and register choice from LTCG cross-module inlining: retail re-reads the descriptor's sound id for each inlined record lookup and preloads the tables pointer right after each call; the falloff-range lookups are laid out differently (retail loads the count g_141E28F68 into a register first and splits the fMin/fMax paths). Tried caching the two volume globals in locals (matches retail now).
