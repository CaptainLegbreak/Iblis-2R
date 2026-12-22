
## 2r-cl07 (claude), 2026-12-22 07:07:42Z

# 0x1410CF0D0 notes (2r-cl07, Dec 22)

Not attempted (it stands for 2 copies). It default-constructs 8 four-float vectors on the stack (sub_1403264A0, the empty constructor, not inlined), then turns 4 boxes (x0, y0, x1, y1) into centre and half-extent vectors, (a + b) * 0.5 and (b - a) * 0.5, built lane by lane with the shufps/movss insert sequence. It then walks a list (count at list+8) of packed 32-bit ids masked with 0xF0FFFFFF and indexes a 16-bit index table and a vertex array. Its open callee 0x1410CD970 is probably inlined in that second loop, so its body is unknown. Solve 0x1410CD970 first. The lane-insert sequence suggests a vector class with per-lane setters (x, y, z, w), not intrinsics.
