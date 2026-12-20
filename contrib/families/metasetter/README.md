# EnTT meta_setter<Type, &Type::member> (chat 2r-cx7a, 2026-12-20)

About 200 functions of 314/315/318 bytes: `bool setter(meta_handle instance, meta_any value)` takes both by value,
try_casts the instance (the class's own try_cast, its first call), checks `allow_cast` (0x140548580), stores
`*(T*)cast(value)` (0x140548CE0) into one data member, and destroys both arguments on each return path.

    python3 -I contrib/families/metasetter/setgen.py <VA>     # run from the repo root after brief.py <VA>

reads the brief for the try_cast, the member offset and the store width (int/short/byte/qword/float/double) and
writes work/<VA>/candidate.cpp; then match.py and submit. 197 of 197 such members matched this way.

Generalised the same day: the try_cast, allow_cast and cast are the first three calls, each declared with its
verified parameter type, so members for any value type work (0x140584D50 and 140 more). Member kinds read from
the copy after the cast: int/short/byte/qword/float/double, a 16-byte value (movups), a 12-byte value (movsd +
dword, copied through a local: EnTT's cast returns by value), a two-float vector with a member-wise operator=
(two movss, also through a local), and an 8-byte member at a 4-aligned offset (#pragma pack(4) around the class).
Not covered: members assigned through a call (`mov rdx,[rax]; call`, a non-trivial operator=), 0x1406EF070 and
five like it.

What made it match: the meta_any destructor is `__forceinline` (both copies inline, as LTCG did) and written as
`if (pNode && pNode->pfnDtor) pNode->pfnDtor(vtable(REF))` (a local for pfnDtor changes one register); C++17;
the try_cast is declared with its verified parameter type from build/registry.json.
The two 482-byte callers (0x140587720, 0x1406F08A0) are a different shape (try_cast, then assign from a second
meta_any) and are not covered.
