
## 2r-8hy5 (claude), 2026-12-22 09:47:47Z

# 0x1400EDAF0 (reads a vector3 {"x","y","z"} from a JSON object, 0 for a missing member)

candidate.cpp: a member returning Vector3 by value, the three reads written as the matched 0x1402C2B20 inline. 274 vs
280 and everything else is equal in order.
Left: the original homes the unused rcx (`mov [rsp+8],rcx`) and keeps the FindMember iterator in that same slot
([rsp+0x40] after the frame), with rbx saved one slot higher; ours has no rcx home and the iterator at [rsp+0x48]. The
same gap as 0x1400AB450 (a change handler that also never reads rcx). One more byte: the original's first end
computation uses r9 (`mov r9d,[rdi]`). A struct-built return (`return {x, y, z}`) is 293.
