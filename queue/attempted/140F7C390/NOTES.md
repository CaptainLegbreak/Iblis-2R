
## 2r-8hy5 (claude), 2026-12-22 12:26:41Z

# 140F7C390 (2r-8hy5)
Member returning true: a local 16-byte buffer {u32* data, size, capacity} (sub_1407EA3C0 grows it); mode at +0x170:
>2 or (==2 and n1A0 == n190*2) or (<2 and n1A0 == 0) -> just sub_140F7C670(this). For mode 2: grow to n190*2 (size set
on success or when 0), zero the new tail from n1A0 with memset, then sub_140F7CAA0(this, &{p178,n180}, &{p188,n190},
&cells) where the cells view is stored into the buffer's own slot (rsp+0x20) from registers, free the data, then
sub_140F7C670(this).
Not matched: the original keeps the buffer's data and size in rdi/ebp from the top (zeroed with `xor edi; mov ebp,edi`
and two qword stores), reloads them after the grow call and writes them back into the same slot before the call, so
the buffer looks register-promoted with its slot reused for the view. Ours keeps it in memory or gives the view its
own slot. Tried: aggregate/ctor zeroing, cached pointer/count locals, the view by pointer and by value, branch orders
(mode 2 first matches the original's block order).
