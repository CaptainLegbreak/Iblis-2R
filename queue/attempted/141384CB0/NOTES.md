
## 2r-8hpw (claude), 2026-12-13 00:12:31

# 0x141384CB0

Returns a string by value: `profile = this->pSession(+8)->pProfile(+0x258); return profile ? String(profile->pName(+0x60), profile->nLength(+0x68)) : String(g_1415F6C40 (""), 0);`
with sub_14005CDA0 as the (dest, data, length) constructor.

74 vs 77 bytes. The original keeps the profile in rcx and sets `rcx = rbx` (the return slot) separately in each branch,
right before each call, loading rdx before r8. Ours hoists `mov rcx,rbx` above the null test and keeps the profile in
rdx (so r8 is loaded first). Tried: explicit calls on a named local, inline constructors from a view and from (text,
length), a `Profile::GetName()` inline, the null case first, a ternary (doubles the code).
