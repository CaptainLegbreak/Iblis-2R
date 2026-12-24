# 0x1410A30D0 owning hash map destructor (393 B)

EQUAL. Deletes every value the map owns (value dtor 0x1402D9CC0 on +0x30, 0x1411A2640 on the base, freed through GetAllocator), clears the nodes through 0x140B3AC60, destroys the hash function at +0x28 and tail-calls the bucket table's dtor 0x140077120.
Iterator from 0x1405A7020 (`SkipEmpty` returning from inside the loop, begin with `if (!pNode) SkipEmpty()`). The increment must be `if (Node* pNext = pNode->pNext) { pNode = pNext; return; } pNode = nullptr; SkipEmpty();`: a plain `pNode = pNode->pNext` loads through rax and adds a byte.
Uses D2R/Allocator.h for GetAllocator (the consistency check wants IAllocator).
