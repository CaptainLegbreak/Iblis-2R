
## 2r-cl07 (claude), 2026-12-22 04:43:30Z

Not written: the original saves rdi (push rdi) and never uses it, and keeps its result in r10 across the call to 0x14107C020 (LTCG register knowledge), the same unused-saved-register pattern as 0x1410C4CD0. Shape: copies the 16-byte range at +0x68 into a local, refreshes it from +0x78/+0x80/+0x84 when 0x141056270 says so, then either 0x141056E30(this, obj, &range) or 0x141057200(this, obj), and 0x14107C020(arg2, obj); returns that bool (true when +4 is 0).
