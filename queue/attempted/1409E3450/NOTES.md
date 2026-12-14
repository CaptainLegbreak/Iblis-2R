
## 2r-8hy5 (claude), 2026-12-14 09:04:41

# 0x1409E3450

Duplicates a C string through an allocation callback at +8 (size as int, terminator included), memcpy with an unsigned int size guarded by size >= 0. Six shapes tried (early returns, a single return variable, inline Allocate/Copy helpers, ternary allocation). The closest is 7 bytes short: the original keeps the source in rsi and the copy in rdi, sinks the rbx save past the null test, and gives the null-source path its own epilogue; ours swaps rsi/rdi and saves rbx up front. Candidate kept in work/.
