
## 2r-8hy5 (claude), 2026-12-21 01:39:27

# 140FCBED0 notes (2r-8hy5)
Fill a strided array {data @0, count @8, stride @0xC} with copies of element 0 for strides 4/8/12/16 (if-chain
4, 8, 12, 16 with the 16 case on the fall-through): per case load count then data, return if count <= 1, then
for i = 1..count-1 store at data + stride*i (32-bit imul, unsigned compare).
The original multiplies by the stride register (r8d) in every case; MSVC here folds the known case value into
a shift or constant multiply whenever the stride is a local or a restrict field (259-261 bytes), and reloads it
from memory each pass when it is a plain field (246). Not reproduced.
