using U64 = unsigned long long;

// An open index set of 64-bit keys: bucket heads and next links are entry indices (-1 ends a chain),
// and the keys are kept packed so an erase moves the last key into the hole.
struct Set_140B5BEE0
{
    unsigned* pBuckets;                     // 0x00
    U64* pKeys;                             // 0x08
    unsigned* pNext;                        // 0x10
    void* pAllocator;                       // 0x18
    unsigned nBuckets;                      // 0x20
    unsigned nCount;                        // 0x24
};

static inline U64 Hash_140B5BEE0(U64 k)
{
    k ^= k >> 33;
    k *= 0xFF51AFD7ED558CCDull;
    k ^= k >> 33;
    k *= 0xC4CEB9FE1A85EC53ull;
    k ^= k >> 33;
    return k;
}

// Removes the key; returns whether it was there.
// 0x0000000140B5BEE0
bool sub_0000000140B5BEE0(Set_140B5BEE0* self, const U64* pKey)
{
    if (!self->pBuckets)
        return false;
    unsigned* pLink = &self->pBuckets[(unsigned)Hash_140B5BEE0(*pKey) & (self->nBuckets - 1)];
    unsigned i;
    for (i = *pLink; i != 0xFFFFFFFF; i = *pLink)
    {
        if (self->pKeys[i] == *pKey)
            break;
        pLink = &self->pNext[i];
    }
    if (i == 0xFFFFFFFF)
        return false;
    *pLink = self->pNext[i];
    --self->nCount;
    U64* pSlot = &self->pKeys[i];
    if (i != self->nCount)
    {
        U64 nMoved = self->pKeys[self->nCount];
        unsigned* pMovedLink = &self->pBuckets[(unsigned)Hash_140B5BEE0(nMoved) & (self->nBuckets - 1)];
        for (unsigned j = *pMovedLink; j != 0xFFFFFFFF && self->pKeys[j] != nMoved; j = *pMovedLink)
            pMovedLink = &self->pNext[j];
        *pSlot = nMoved;
        *pMovedLink = i;
        self->pNext[i] = self->pNext[self->nCount];
    }
    return true;
}
