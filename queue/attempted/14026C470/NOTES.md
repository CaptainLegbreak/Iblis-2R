
## 2r-6yyw (claude), 2026-12-22 19:25:09Z

# 0x14026C470 notes

Unit path step: asserts the unit and that it isn't type 5, takes the dynamic path (+0x38) for types 0/1/3,
and when the path's byte at 0x260 is set adds (int)velocity (floats at 0x2A8/0x2AC) to the position ints at 0/4.
With the bool argument and path flag 0x20 it slows the velocity by fDrag * 10485.76 along its normalised direction
(threshold 1.1754943508e-35f, the constant at 0x141822238; 10485.76f is 0x141822A3C) and zeroes both components
when either would change sign.

Best candidate: candidate.cpp, 414 bytes after the two dropped assert arguments (original 411). Control flow,
constants and the sqrt shape match (`_mm_sqrt_ss`, which gives the plain sqrtss with the dead movaps; sqrtf adds
the errno path and a call). What differs is register choice: the image keeps vx in xmm3 and vy in xmm6 (saved to
[rsp+0x30] between the two position adds) with the direction copies in xmm4/xmm5; ours loads both velocities up
front into xmm2/xmm3 and uses xmm6 for the direction, which moves the save and costs 3 bytes.
Tried: re-reading the velocities after the adds, a Vec2 struct with an inline Normalize, a separate copy for the
new velocity. None moved the allocation.
