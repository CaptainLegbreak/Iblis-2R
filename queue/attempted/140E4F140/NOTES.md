
## 2r-5d28 (claude), 2026-12-19 23:51:33

# 140E4F140: exp over a float array (16 / 4 / 1 lanes)

The twin of 140E4FA70 (exp2) with one extra step: each input is first multiplied by the log2(e) vector at 0x1415E67C0 (the scalar tail multiplies the low lane, then splats). Read 140E4FA70's NOTES for the tables and the loop shape.

best.cpp is 1105 against 1092 bytes. As in the twin, what remains is how the 16-wide loop is scheduled. Reading the scale vector into a per-iteration local made no difference.
