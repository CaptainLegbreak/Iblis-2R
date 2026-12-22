
## 2r-cl07 (claude), 2026-12-22 11:19:06Z

# 0x140373D50

Walks every second tile in the first 12x12 tiles of a rectangle (x, y, width, height at +0/+4/+8/+C), asks 0x140370470(room, rect, &point, 1, 1) whether the spot is free, and hands each free spot to 0x14032C4B0(level, room, &point), stopping after 32; always returns 1.

Logic and control flow match. Only the setup differs (55 bytes): the original clamps width into r13 and adds x in place, and adds y from memory to the clamped height; ours computes the same ends with a different register choice. Tried min written inline, as a helper, in the loop conditions, with signed fields, and with the clamps ordered differently; all gave the same or worse code.
