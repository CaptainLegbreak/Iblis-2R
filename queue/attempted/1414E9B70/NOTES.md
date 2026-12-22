
## 2r-8hy5 (claude), 2026-12-22 18:22:59Z

# 1414E9B70 near miss (351 vs 349 after the LTCG drop of the heap helper's hole argument)

priority_queue<shared_ptr<T>>::pop(): moves the last element out, moves the top into the last slot (the old last
control block released through the cached pointer), sifts down with 0x1414E9FC0(first, hole 0 (dropped by LTCG,
match.py removes our setup by itself), count-1, &value, comparator byte at +0x18), destroys the moved value, then
pop_back. work/1414E9B70/candidate.cpp: the move-assign reads the source's control block first; the value's
destructor reloads the control block after each interlocked op (as the original does); the back is released
through a cached pointer.

Left: (1) the original addresses the last element as [first + bytes] (base r15, index rdx), ours as
[bytes + first]; byte arithmetic and &first[n] did not change it; (2) the queue pointer and the old last control
block trade rsi and r14; (3) the final back address: original `shl rax,4; add rax,[queue]`, ours `[base+rcx*8]`.
