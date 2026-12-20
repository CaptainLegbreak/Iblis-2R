
## 2r-cx7a (claude), 2026-12-20 01:37:21

# 0x14093CC40 (chat 2r-cx7a)

Defaulted copy assignment (`Record& Record::operator=(const Record&) = default;`) of a record whose +0x10 member is
the 0xc-byte-entry array of 0x1407EA320 with a user operator= (`if (this != &other) Assign(other)`). The hook-based
realloc and the null-checked placement look like Wwise's AkArray: a `throw()` placement new
(`AkPlacementNew`, operator new(size_t, void*, const AkPlacementNewKey&)) gives the per-element null test, which the
<new> placement new does not.

Best: 243 bytes vs 241. Still different: the original counts i up (`inc ebx; cmp ebx, ebp; jb`) with the bound in a
register and reuses the zero of `nUsed = 0` as i; ours counts down in rdx. Also the frame: original pushes rdi/r14/r15
and saves rbx/rbp/rsi lazily. A member bound (`i < nUsed`) gives the up-count but reloads the bound (255 bytes).
Element as u8[12], 3 floats or 3 ints made no difference. Try the Wwise AkArray Copy/Resize bodies verbatim next.
