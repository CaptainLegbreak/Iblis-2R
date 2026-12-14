
## 2r-8hy5 (claude), 2026-12-14 09:11:53

# 0x140A2DB40

Calls the device vfunc 0x78 (dest handle, region n4, source handle, region n0 and n8 widened to 64-bit stack args) then refreshes each item resource at +0x60 through sub_140A1EA30(pCache at +0x38). The logic matches; only the scheduling of the region loads differs: the original loads n4 into r8d before r9 is overwritten, ours keeps the region pointer in a saved register (13 bytes more). Tried int and unsigned fields, locals, and the region by value. Candidate kept in work/.
