
## 2r-8hy5 (claude), 2026-12-14 06:21:32

# 0x14103CFA0

Gets a two-int size from sub_14103F9A0 into an 8-byte local with a stack cookie, then returns it as floats
multiplied by 1.0f / (float)(unsigned)source->+8.

Only 2 bytes differ: the original saves rbx in the third home slot ([rsp+0x18]) and ours in the second
([rsp+0x10]). Everything else is equal, including the cookie: the local needs to be a GS buffer, so it is written
as a union with an 8-byte char array (a plain int pair gets no cookie). Tried a pointer return, a by-value return
with a constructor, an extra unused parameter and a local copy of the source parameter. Home-slot family.
