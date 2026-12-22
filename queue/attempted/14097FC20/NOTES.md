
## 2r-8hy5 (claude), 2026-12-22 18:18:20Z

# 14097FC20 not matched (362 vs 351): needs an LTCG dropped-argument entry

Creates a 2D texture (desc type 2, size clamped to >= 1x1, depth and array size 1) and runs 0x140980030 (desc,
flag, user value, callback by value), 0x140980240 (format), 0x140980330 (usage, mip levels); returns rcx.
work/14097FC20/candidate.cpp is structurally right (callback copy through 0x1400781C0, by-value callback destroyed).

Blocker: the original never sets the 6th argument of 0x140980030 ([rsp+0x28] is left alone, the callback goes to
[rsp+0x30]), so LTCG dropped it; 0x140980030 is not in build/ltcg_dropped_args.json, so our `mov [rsp+0x28],eax`
(the unused 10th parameter forwarded) stays. Owner: please consider adding 0x140980030 argument 6 (the sibling
0x14097FD80 has the same call). Also left: the clear colour is loaded with movaps (by-value 16-byte-aligned type)
and stored unaligned at desc+0x2C; __m128 or an aligned struct by value still gave movups here, and an aligned
member type moved the field to 0x30.
