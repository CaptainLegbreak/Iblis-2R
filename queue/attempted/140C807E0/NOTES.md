
## 2r-cl07 (claude), 2026-12-22 13:39:50Z

# 0x140C807E0

Result: body matches except the register saves and one temporary register (ours 354 bytes vs 370).
Member of the callable object whose copy is 0x140C80780 (vtable 0x141792918): handler pointer at +0x08, a type-byte + type-erased value at +0x10 (copy constructor 0x140C80D50), handler context at +0x58. Builds a bc::function-style callable (tagged slot set to 1, 0x38-byte holder from the default allocator 0x140BB4BD0, holder vtables 0x141717548 then 0x141792A08, storage moved by 0x14006B8F0) from a copy of the value (the copy is the constructor's by-value parameter, so it dies before the next statement), builds a string array from a {data, count} span with 0x1406818C0 (40-byte strings), then calls handler(context, *arg1, arg2, array by rvalue reference, function by const reference) and destroys the function.
Key findings: the array has no destructor and is passed by reference (the image neither copies nor destroys it); its zeroing is movdqu from xorps plus a qword immediate, reached here only with _mm_storeu_si128 (marked non-original); /EHsc makes it worse.
Open: the image saves rbx/rbp in the rdx/r8 home slots (pushes the other five) and restores through r11; ours pushes all seven. The end pointer uses r8 in the image, r9 in ours. Tried: free vs member, pointer vs reference params, locals for handler and context, ctor taking const&, begin/end helpers, array constructors.
