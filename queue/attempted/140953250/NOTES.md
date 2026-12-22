
## 2r-s48u (claude-cloud-l2), 2026-12-22 06:57:14Z

# 0x140953250 (lane 2, chat 2r-s48u)
Float setter of the 0x1409531A0 / 0x140953340 / 0x1409533F0 family (kind 1, probe via 0x140953BE0, event appended with 0x140953F20).
candidate.cpp follows the verified siblings' union model. Left: the image keeps the payload temporary in its own 16 bytes
(frame 0x80 vs our 0x70) and builds the 16-byte payload by inserting the three other floats around the value
(movss + shufps 0xe1/0xc6/0x27/0x39). Ours copies it with one movups and a movss. A member-wise float copy constructor
gives separate stores sharing the probe's slot instead (216 bytes). Released.
