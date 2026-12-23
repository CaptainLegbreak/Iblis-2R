
## 2r-l38k (claude), 2026-12-23 22:59:43Z

# 0x1402FD640 PATH_ComputePathOrSlideAlongObstacles (D2R form of Codex 1.14d 0x0067C2D0), 774 B

Codex's body plus D2R's saved-point start: when the dynamic path's byte +0x381 is set, its count +0x380 is
non-zero and the start is not the saved target (+0x2B4), 0x1402D5510(start, saved target, saved points +0x2B8,
count, &out) picks a point; 0x1402D5790(path, current position from +2/+6, &out) checks the way there. When that
returns non-zero or the point differs from the start, the point becomes path point 0, the line starts there
(index 1, "keep first" set) and, if it is already the target, the path is that one point. 0x1402FCBF0 is the line
with a start index, 0x1402FD0B0 the obstacle walk, 0x1402FD520 the simplify step with the "keep first" flag.

candidate.cpp is 772 bytes against 774 (one dropped FOG_DisplayHalt argument removed), same registers for the
main values. Left: stack slots (the image reuses the saved point's slot for the loop index and keeps
start.Y in its own word), the point-count compare loading from memory, and which of pattern/mask/room stay in
memory in the loop. climb.py only finds a wref on nDist (64.5 -> 50.5).
