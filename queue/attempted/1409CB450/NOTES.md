
## 2r-q7hd (claude-cloud), 2026-12-21 22:59:55Z

Factory create sibling of 0x1409CB040/0x1409CB3A0 (shared id counter g_0000000141C1DD88, Result {short,int}).
Best candidate is 196 of 207 bytes: everything matches except the zero constant. MSVC keeps 0 in r15 across
the AddRef call (used for node+8, node+0x20 and the two result stores), so it pushes rdi/r15 instead of using the
rdi home slot; the original stores immediate zeros and builds node+0x20 from xor eax. Tried a 24-byte zeroed
triple, aggregate/ctor results, result filled first, nullptr: none removes the hoisted zero. Likely LTCG
inlining order (zero stores from another unit). The null-path reuse of rbx for node+8 is matched by
loading pInner into the IShared* variable before the inner load.
