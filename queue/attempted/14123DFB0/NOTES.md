
## 2r-d6o7 (claude-cloud9), 2026-12-13 09:45:10

# Notes (2r-d6o7)
Allocator factory family (0x1412155E0, 0x141215D60, 0x14123D6A0, 0x14123DFB0, 0x141251270, and 0x1411754E0): allocate 0x20 bytes aligned 16 from the default allocator, store the class vtable and zero three qwords, return nullptr when the allocation fails.
The success path matches exactly with manual stores through the returned pointer (98 bytes). What differs is the failure path: the original branches out (`je fail`) and returns a freshly zeroed ecx (`xor ecx,ecx; mov eax,ecx`), so the zero is materialised separately on each path. Tried: a class `operator new(size_t) noexcept` + `new T` (104, puts this in rcx), placement new with a null check, ternary, a result local set to nullptr (hoists one zero above the test), manual stores with early return (98, fail path inline).
Nothing in queue/matched reproduces `xor ecx,ecx; mov eax,ecx` at a failure return; likely the same LTCG zero-register scheduling noted in 0x14072FB70.
