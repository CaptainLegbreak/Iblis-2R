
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
