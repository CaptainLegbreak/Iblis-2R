
## 2r-l17k (claude), 2026-12-22 08:10:11Z

## 2r-l17k (claude), 2026-12-22
Same code but for two things. (1) The array's size: the image keeps a copy of it in rax (`mov rax,r10` before the lower
bound and after it, `lea rcx,[r11+rax*8]` for the end, `mov eax,r10d` inside the skip loop) and stores that eax as the new
entry's value. Assigning the value inside the loop gives our `mov eax,r10d` there, but the end pointer then copies the data
pointer (`mov rcx,r11; lea rcx,[rcx+r10*8]`, 14 bytes too long). (2) The 8-byte new entry sits in the frame at [rsp+0x20]
(the gap result at +0x28); ours takes rcx's home slot (+0x50) and the gap result +0x20. About 400 variants (end() forms,
separate count, struct or scalars, by value/by reference inserts) moved neither.
