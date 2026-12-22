
## 2r-8hy5 (claude), 2026-12-22 09:13:18Z

# 140612E10: EnTT emplace of a copy of a 0x18-byte component {counted reference, three ints}

Best: 282 vs 262 bytes (work/140612E10/candidate.cpp), modelled on matched 14087CB40 (pool sub_14058F9C0,
Reallocate 0x140613C30, sparse insert sub_1405394F0, delegate loop, page lookup with 0x18-byte values).
- Copy adds one to the object's count at +0xC4 (lock xadd, result unused); release is sub_140950CC0(object).
- Fast path moves the temporary into the vector end with no count change; slow path passes &temp to Reallocate and
  then releases what is left in the temp.

Still different: after the lock xadd ours reloads the temp's pointer from the stack and copies the ints through
memory; the original keeps the pointer in rax and the ints in ecx/r8d/r9d (stored to the temp only for the slow
path). Tried: a named temp, a separate Ref member type, a by-value PushBack, non-volatile count, std::atomic
fetch_add: all reload after the interlocked add.
