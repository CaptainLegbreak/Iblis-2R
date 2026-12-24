
## 2r-cx7a (claude), 2026-12-24 00:49:44Z

one byte at +0x101: lea r9, [rdi+rsi] (the size as base, the data as index) where ours has [rsi+rdi]. With Job taking the size before the data (candidate shape 'n') the base is right, but the size then lives in rbx and is loaded after the data. Tried the sum in nine spellings, const references, spans, locals, both parameter orders of all three constructors, C++14 and 17, two walks (1660 sources)
