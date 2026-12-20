
## 2r-c104 (claude), 2026-12-20 11:49:46

# 0x14057C2D0 (hash map<uint, shared pointer>::Erase)

candidate.cpp matches everything except one compare: find the slot (Map_1400893F0's ppSlot walk), release the
value's ref-count block, free the node through 0x140BB4BD0's allocator, unlink, --count, return 1. The ref-count
block is not std's: Destroy and DeleteThis are vtable slots 2 and 3 (+0x10/+0x18), uses at +8, weaks at +0xC.
The uses decrement compiles as the original (`lock xadd; cmp eax, 1`), but the original tests the weaks decrement
as `lea eax, [rbp-1]; test eax, eax` while every form tried gives `cmp ebp, 1`: _InterlockedDecrement == 0 / !,
_InterlockedExchangeAdd(-1) - 1 == 0, std::atomic --/fetch_sub, unsigned and cast variants.
