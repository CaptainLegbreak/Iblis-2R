
## 2r-fr7q (claude), 2026-12-22 03:32:00Z

## 2r-fr7q, 2026-12-22
Deleting destructor (plain-function form, no vtable store in the original): table at +0x50 (0x141351E60), shared_ptr
at +0x40 and +0x30 (STL _Decref/_Decwref with _InterlockedDecrement), map at +0x10 (0x141378A90), free on flags&1.
best.cpp is 2 bytes short: the original keeps `this` in rbx and the control block in rdi (ours the other way), and in
the second shared_ptr's weak release writes `lock xadd [rdi+0xc],esi; lea eax,[rsi-1]; test eax,eax` where ours
folds to `cmp esi,1`. Tried: explicit decrement in the dtor, STL member functions, ExchangeAdd(-1)-1, a named result.
