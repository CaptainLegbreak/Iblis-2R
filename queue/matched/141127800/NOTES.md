# 0x141127800 owning hash map destructor (393 B)

EQUAL. Deletes every value the map owns (value dtor 0x1403231B0 on +0x30, 0x141226EB0 on the base, freed through GetAllocator), clears the nodes through 0x140BB4BD0, destroys the hash function at +0x28 and tail-calls the bucket table's dtor 0x140085E30.
Iterator from 0x140616010 (`SkipEmpty` returning from inside the loop, begin with `if (!pNode) SkipEmpty()`). The increment must be `if (Node* pNext = pNode->pNext) { pNode = pNext; return; } pNode = nullptr; SkipEmpty();`: a plain `pNode = pNode->pNext` loads through rax and adds a byte.
Uses D2R/Allocator.h for GetAllocator (the consistency check wants IAllocator).
