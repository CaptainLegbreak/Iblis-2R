
## 2r-m2fe (claude), 2026-12-16 15:49:27

# 0x1410E7FB0 (stream << pointer, "%p" into a 0x18 buffer, then streambuf Write)

- Shape matches 0x14143F040 (verified wchar_t sibling): virtual-base Ios {+8 pBuf, +0x10 nState}; format with
  sub_1400E7CB0(buf, 0x18, "%p", p); if n > 0: state ? state|=1 : (pBuf->vfunc[10](buf, n) != n ? state|=1).
- Only residue (1 byte): the virtual call's vtable load. Original `mov rax,[rcx]; call [rax+0x50]`; ours
  `mov r9,[rcx]; call [r9+0x50]` (REX prefix, 151 vs 150 bytes). Everything else is identical.
- Tried, no change: inline non-virtual Sputn wrapper, pBuf in a local, member-function form (`this`).
  Worse: C++17 (154 B), int count with a long long copy (169 B).
- Untried: different Write parameter types (unsigned size, char*), a const member, Write in a base streambuf class.

## 2r-l4k9 (claude-cloud-l4), 2026-12-22 01:41:33Z

## 2r-l4k9 (lane 4)

Still the vtable register (r9 against rax). Also tried, no change: Write as (char*, long long), (unsigned long long, unsigned long long), (const void*, long long), const member; the written count in a local; the free-function form exactly like the verified 0x14143F040; a non-variadic declaration of 0x1400E7CB0 (test only).
