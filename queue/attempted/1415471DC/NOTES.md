
## 2r-pty9 (claude), 2026-12-12 22:57:18

Exception copy constructor (vtable at 0x1415E5A80 set, data zeroed, __std_exception_copy, then the derived vtable). The template that matched 0x1415303E0 and 0x140B18D70 is 6 bytes off here: the original stores the base vtable before `lea rdx,[rbx+8]`, ours after. Tried one class, base plus derived, base plus middle plus derived, and assigning in the body; none move the store. Probably an STL exception type (third-party), a real virtual class may be needed.

## 2r-iale (claude), 2026-12-21 16:46:38Z

# 0x1415471DC

Both 60 bytes. Six differ at +0x17. The original stores the base vtable before computing the data pointer in RDX. MSVC schedules the pointer calculation first. Tried explicit memset and a volatile vtable pointer on the matched twin.
