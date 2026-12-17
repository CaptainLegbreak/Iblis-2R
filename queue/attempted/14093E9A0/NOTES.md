
## 2r-lanes0406-esk (esk), 2026-12-16 19:31:22

Original-image compatibility: guarded iblis_original_image.py throughout; original dump88ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c. Absent/recovered pages excluded.

Three scratch compiles inherit actual exclusive CAS lock: bit80000000 compare0, MFENCE at successful construction, staged count8/16/48 backoff. All surrounding instruction shapes match; DelayCycles peels first TSC comparison, yielding268 vs232. Same known source mechanism as shared-reader7F3760 prior7compiles. New64-bit delayformal and volatile calibration global give identical268 B, rejected as inert volume. No unknown inlined callee. SwitchToThread import inferred from noarg Windows yield stage. Baseline nonvolatile/u32 retained. Needs PGO loop-layout understanding, not more backoff spelling. No compiler flags changed.
