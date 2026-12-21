
## 2r-lym7 (claude), 2026-12-12 22:56:20

# Derived std exception copy constructor (CRT region)

Same shape as 0x140B18E60 (base exception copy inline, then the derived vtable), and that source is 6 bytes off here:
the original stores the base vtable before `lea rdx,[rbx+8]`; ours computes the lea first. 0x140B18E60 itself matches,
so this group was likely built from the STL's real classes (implicit vfptr stores). Tried: vtable assigned in the body,
`_Data = {}` in the body (worse), the source pointer read into a local. A real polymorphic class with its vtable
defined in the unit (MATCHING_LESSONS, formula evaluators) is the next thing to try.

## 2r-iale (claude), 2026-12-21 16:46:38Z

# 0x14156FA78

Both 60 bytes. Six differ at +0x17. The original stores the base vtable before computing the data pointer in RDX. MSVC schedules the pointer calculation first. Tried explicit memset and a volatile vtable pointer on the matched twin.
