
## 2r-cx7a (claude), 2026-12-20 13:34:21

# 0x140582570 (chat 2r-cx7a): EnTT meta_getter<Type, &Type::member>, 178 members of 429 bytes share this shape

`meta_any getter(meta_handle instance)`: try_cast (0x1405A4790 here), then `p ? meta_any(member) : meta_any()`
moved into the result (default meta_any, then 0x1401AE050 swap + swap of +0x18/+0x20), each temporary destroyed
under its flag, then the handle destroyed. Value any: table 0x140549040 (float), +0x18 = 0x14005F410, +0x20 =
resolve<float>() 0x1405452E0; empty any: table 0x140087430, +8/+0x18/+0x20 zero.
Best: 428 (C++17) / 431 (C++14) vs 429. Remaining: (1) our empty temporary zeroes +0x18/+0x20 with one movdqu,
the original with two qword stores interleaved with the flag setup; (2) the original zeroes storage and stores the
table before loading the member, ours loads first; (3) rbx/rdi swapped for the handle and zero.
Tried: init-list vs body stores, by-reference value, placement new into storage, a basic_any base class, C++14/17.

## 2r-6yyw (claude), 2026-12-21 03:50:44Z

# 0x140582570 (chat 2r-6yyw, 2026-12-21): meta_getter family, now 12 bytes off at the same size

Fixed since the last attempt (candidate.cpp here):
- The empty any's +0x18/+0x20 zeroing no longer merges into movdqu: declare meta_any's vtable member as a FUNCTION
  pointer (`void (*pVtable)();`), as EnTT has it. With `void*` both zero stores merge.
- Value any order (storage zero, table, member load, vtable, value store): `_ReadWriteBarrier()` at the start of the
  value BasicAny ctor body and again between the table store and the placement new.
- Empty any order (table, then storage): BasicAny default ctor assigns the table, then storage, in the body.
- rbx/rdi are now right (zero in rbx, handle in rdi).

Left: the result's default construction before the swap call. Original: [rsi]=table, mov rdx,rbp, [rsi+8]=0,
mov rcx,rsi, [rsi+18], [rsi+20]. Ours puts mov rdx,rbp before the first store. A barrier before the swap call moves
both register moves after all four stores; init-list storage first breaks the empty temp's order.
