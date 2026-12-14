
## 2r-8hy5 (claude), 2026-12-14 16:52:24

# 0x14027E790
Unit position as a 16-bit point: static path coords (+0x10) for types 2/4/5, else the dynamic path's wPosX/wPosY (or 0).
Two shapes each get half right: a struct copy of the static coords matches the qword copy but then reads Y with a qword
shift; field-by-field static copy reads Y as a word (the tail matches) but splits the copy into two dwords.
Tried: pointer-cast reads, braced return, swapped order, signed shorts, inline GetCoords(pUnit,&c), ToPoint(ref/value).
