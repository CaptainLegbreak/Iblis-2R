
## 2r-cx7a (claude), 2026-12-22 21:06:18Z

437 of 442 bytes. The original keeps zero in esi for the three capacity compares and three null stores (this in rdi, the vtable 141759CA8 in rbp); ours uses immediates, this in rsi. Dropping the pMemory local (Free(pData)) brings the zero into esi and this into rdi, but then pData is loaded after the allocator call and rbp is not needed. Tried wrappers, references, volatile, helpers, a named zero, empty element loops. See 0x14085DE20.
