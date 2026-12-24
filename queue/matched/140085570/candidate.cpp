extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);

// One block of a bump allocator: capacity and bytes used, then the data.
struct ArenaBlock_140085570
{
    unsigned long long nCapacity;   // 0x00
    unsigned long long nUsed;       // 0x08
    char pad10[8];
    char aData[1];                  // 0x18
};

struct Arena_140085570
{
    ArenaBlock_140085570* pBlock;   // 0x00
};

struct Arena_140085320;
void* sub_0000000140085320(Arena_140085320* pArena, size_t nSize);   // 0x0000000140085320

// Resizes an allocation from a bump allocator: grows the newest allocation in place when the block has room, keeps the
// old one when it is already big enough, and otherwise allocates anew and copies.
// 0x0000000140085570
void* sub_0000000140085570(Arena_140085570* pArena, void* pOld, unsigned long long nOldSize, unsigned long long nNewSize)
{
    if (!pOld)
        return sub_0000000140085320((Arena_140085320*)pArena, nNewSize);
    if (!nNewSize)
        return nullptr;

    unsigned long long nOld = (nOldSize + 7) & ~7ull;
    unsigned long long nNew = (nNewSize + 7) & ~7ull;
    if (nOld >= nNew)
        return pOld;

    ArenaBlock_140085570* pBlock = pArena->pBlock;
    unsigned long long nStart = pBlock->nUsed - nOld;
    if (pOld == pBlock->aData + nStart && nStart + nNew <= pBlock->nCapacity)
    {
        pBlock->nUsed = nStart + nNew;
        return pOld;
    }

    void* pNew = sub_0000000140085320((Arena_140085320*)pArena, nNew);
    if (!pNew)
        return nullptr;
    if (nOld)
        memcpy(pNew, pOld, nOld);
    return pNew;
}
