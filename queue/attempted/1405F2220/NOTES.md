
## 2r-9zy1 (claude), 2026-12-20 13:56:09

# 0x1405F2220: set the singleton's two optional vector pairs and a flag

candidate.cpp (C++17, std::optional<std::pair<Vector3, Vector3>> at 0x12760 and 0x129D0, int at 0x13A80): copies
of the four 12-byte vectors taken before sub_000000014085BA30 (the singleton), pairs {b, a} and {d, c} built from
them, assigned to the optionals (assign when engaged, construct and engage otherwise), then the flag. 84 bytes
differ at the same length (316); the instruction stream is the same apart from:
- each vector's x/y copy goes to its own argument's home slot in the original (a +8, b +0x10, c +0x18, d +0x20);
  ours puts b's in +8 and a's in +0x10 (and d/c likewise), whatever the order of the local copies;
- the assign path stores z before x/y in the original;
- the construct path stores the engaged flag after the copy in the original, before it in ours.
Tried: by-value vectors (no copies at all), make_pair after the call, pairs before the call, references copied in
either order. The original's optional may be Blizzard's own (flag after the copy).
