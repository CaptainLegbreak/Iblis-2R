
## 2r-8hy5 (claude), 2026-12-20 23:23:10

# 14143ED20
Wide-char buffer write (streambuf xsputn shape): free space [+0x28, +0x30), Overflow at vtbl+0x58 returning 0xFFFF on
failure; per pass: if full, overflow one char (break on failure) then recompute space; copy min(count, space) with
memcpy; count recomputed as (end - p). Returns characters written. Control flow and every instruction match; left is
register allocation (192 vs 197): the original keeps the count in rbp and the byte size in rbx (r12 = 0xFFFF, r15 =
start, push r15), ours shares rbx for count and size and saves one register fewer.
