
## 2r-m2f7 (claude), 2026-12-16 15:27:02

# 0x1407704E0: non-virtual destructor that deletes owned elements, then frees the pointer array

Callers (0x1407DA1AF, 0x1407DB63F: `call` then the default-allocator free of the object; 0x1407DA68E: tail `jmp`
on `[r14+0x20]`) show it is a plain destructor. Layout: +0x30 `T** pData`, +0x38 int capacity, +0x3C int count;
elements deleted through their virtual destructor (slot 0, flag 1); then the default allocator (lazy
g_141E3F510/g_141E3F448/vtable g_14169B820, the usual inline GetAllocator) frees pData via slot 4 if non-null.

## Matched so far
- The loop shape: `if (nCount > 0) { pp = pData; end = pData + nCount; while (pp != end) delete *pp++; pData = reload; }`
  gives the original's load / `add rbx,8` / test order exactly (best.cpp). A for-loop with `++pp` after puts the add
  after the call.
- GetAllocator() before the `if (pData)` test matches (allocator install first, then the null test).

## Remaining difference (2 bytes)
The original ends `call [rax+0x20]; mov rbx,[rsp+0x38]; add rsp,0x20; pop rsi; ret`: no tail call, `this` in a
pushed rsi, rbx saved in rdx's home, rdi shrink-wrapped into rcx's home. Every form we compiled tail-jumps
(`jmp [rax+0x20]`), which also swaps the save slots (push rbx, rsi in rcx's home).

## Tried (all still tail-jump)
- free function vs `Owner::~Owner()` with an inline member `Array::~Array()` doing the free;
- template Array with begin()/end() and a range-for inside an inline DeleteAll helper;
- dead member stores after the free (they are kept, not dead: adds bytes);
- a `while (false) Probe(1);` dead temporary with a non-trivial destructor (protobuf DCHECK trick): still a jmp;
- C++17 for both the function and the destructor shape.

## Next ideas
Something LTCG removed after deciding against the tail call (cf. 0x1411F2ED0 NOTES: a dead address-taken local),
e.g. an iterator pair or a by-reference range object that survives to frame layout; or the destructor being an
LTCG-specialised copy. Compare with other image functions ending `call [rax+0x20]; ... ret` after the same inline
GetAllocator to find a verified one.
