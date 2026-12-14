
## 2r-8hy5 (claude), 2026-12-14 11:19:11

# 0x140C49BF0
Logic matches (slot 0x98 at +0x1E188, record 0xDB0 at +0xD3B18, size-then-bytes compare, returns 0/1/2).
The original materialises zero once in saved rbx and uses it for every byte flag compare and both returns
(setne bl; lea eax,[rbx+1]); ours compares against immediates and needs no saved register.
Family: register allocation.
