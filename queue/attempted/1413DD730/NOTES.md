
## 2r-s48u (claude-cloud-l2), 2026-12-13 13:23:37

# 0x1413DD730

Generated protobuf message Clear(): zeroes 0x38..0x47 and 0x50..0x5F, clears the string at +0x48 (has-bit 4) unless it
is the shared empty string g_141DEAF58, zeroes +0x78, clears the repeated field at +0x60 (0x1407245B0), has-bits and
the unknown-fields string at +0x08. Structure and order match. Two differences remain: retail writes every zero as an
immediate (no zero register, so only rbx is saved), while our build keeps zero in rdi; and retail tests the has-bit as
`shr eax,4; test al,1` (a bitfield read after reloading the dword). The zero-register difference is the same LTCG
pattern as the alloc relatives. Released.
