
## 2r-8hpw (claude), 2026-12-12 23:42:32

# Notes

Constructor of a std::exception-derived error from a message: base vtable 0x1415E5A80, `_Data` zeroed,
`__std_exception_copy({msg, true}, &_Data)`, then the derived vtable. Same open shape as 0x141547158 (see its
notes): everything matches except scheduling: the original computes `xorps` and stores the message before
`mov [rbx],vtable; lea rdx,[rbx+8]`, ours computes `lea rdx,[rbx+8]` first (15 bytes differ from +0x18). Tried a
free function, base plus derived constructors, assigning the vtable in the body, separate stores into the init
data, `const` vtables, noexcept/__cdecl, and real virtual classes (same order; also needs vftable markers).
Probably the C++ library's own code or a link-time scheduling difference.
