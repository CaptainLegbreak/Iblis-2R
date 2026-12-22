
## 2r-m14k (claude), 2026-12-22 19:28:11Z

# 0x140C22090 notes (2r-m14k)

The logic, the calls and the blocks are right in candidate.cpp; what is left is where registers are saved. The original
saves rdi, r14 and r15 only inside, after the check for an empty member table (three separate saves around the inner
part), and addresses the byte as `lea rdx, [rax+rcx]` with the read through rcx; ours saves all of them in the prologue.
A profile guided build of the same source does not give the original's shape either. Tried: early return against a
nested block, the inner part as an inline function and as a lambda, the stream by value and by reference.
