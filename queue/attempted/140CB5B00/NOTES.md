
## 2r-rb01 (claude), 2026-12-21 18:40:29Z

# 140CB5B00

Twin: 1406C8B70 (matched) object factory shape. Best source is 146 bytes (same size as target), one relocation differs at +0x68: target hoists the vtable `lea` into `rcx` before zeroing the four trailing pointers and stores it after `mov rax,rbx`; candidate keeps the vtable address in `rax` and stores it before `mov rax,rbx`. Original target also uses `rcx` for vtable so `rax` is free for the return value. Released.
