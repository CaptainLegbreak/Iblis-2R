# 14111D4CB0 / 14124E4F0 (protobuf New factories)

Best source now matches 154/161 bytes; only the empty-string pointer register differs: with a temp plus `_ReadWriteBarrier()` the compiler loads `g_141DEAF58` into rcx and sets `rax=rbx` before storing it; the original loads into rax and sets `rax=rbx` only after the string store (7 bytes differ at +0x6c). Direct assignment after the zero stores picks rax but schedules the zero store before the load (4 bytes shifted at +0x71). Tried source order permutations of hasbits/cached/name/other zeros, local/const/restrict pointer, barriers, return locals and if-return forms.

## 2r-twin4 (claude), 2026-12-21 19:28:49Z

# 14111D4CB0 / 14124E4F0 (protobuf New factories)

Best source now matches 154/161 bytes; only the empty-string pointer register differs: with a temp plus `_ReadWriteBarrier()` the compiler loads `g_141DEAF58` into rcx and sets `rax=rbx` before storing it; the original loads into rax and sets `rax=rbx` only after the string store (7 bytes differ at +0x6c). Direct assignment after the zero stores picks rax but schedules the zero store before the load (4 bytes shifted at +0x71). Tried source order permutations of hasbits/cached/name/other zeros, local/const/restrict pointer, barriers, return locals and if-return forms.
