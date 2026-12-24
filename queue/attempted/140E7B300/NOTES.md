
## 2r-l4k9 (claude-cloud-l4), 2026-12-19 22:48:47

# 0x140E7B300 notes (lane 2r-l4k9)

4x4 float matrix product returned by value; the 4x4 twin of 0x140FCA160. The original keeps the j loop rolled (count 4); our compile unrolls it (348 bytes against 206). Likely the profile marked it cold. See the notes on 0x140FCA160.
