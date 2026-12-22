
## 2r-7a4c (claude), 2026-12-22 03:06:06Z

# 1407FBC20: under the map's critical section, walks every node of the hash map and runs the
# 1407FBBB0 visitor inline (appends an add-ref'd copy of the node's value to an AkArray)

candidate.cpp: 221 bytes against 220. The control flow and the instruction order now match the
original, including `i = n` when the buckets run out. What's left is register allocation. The
original keeps the bucket index in edi, the bucket count in ebp, the node in rsi, the lock in rbx
and the array in r13; ours takes other registers, so its first push gets a rex prefix. The original
also loads the next node through rax (`mov rax,[rsi+10h]; mov rsi,rax; test rax,rax`).

Tried with no change, still 221: a next temp, a do/while, a lock-pointer local, swapping the
declaration order, ignoring the visitor's result, and a ForEach member that takes the visitor as a
function pointer. An iterator class with operator++/!= gave 225 (it reloads the map fields after
the call). A lock guard gave 211.
