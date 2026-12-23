// Spatial hash set insert: finds the slot of a three-integer key, or takes the first free one for the entry and counts it.
struct Key_141079440
{
    int x;                                  // 0x00
    int y;                                  // 0x04
    int z;                                  // 0x08
};

__forceinline bool operator==(const Key_141079440& a, const Key_141079440& b)
{
    for (unsigned int i = 0; i < 3; ++i)
    {
        if ((&a.x)[i] != (&b.x)[i])
            return false;
    }
    return true;
}

struct Entry_141079440
{
    Key_141079440 tKey;                     // 0x00
    int nState;                             // 0x0C  negative: free
};

struct Index_141079440
{
    int nValue;

    __forceinline Index_141079440(int n) : nValue(n) {}
};

struct HashSet_141079440
{
    Entry_141079440* pEntries;              // 0x00
    unsigned int nCapacity;                 // 0x08
    unsigned int nCount;                    // 0x0C

    Index_141079440 Insert(const Entry_141079440& tEntry);
};

__forceinline unsigned int Hash_141079440(const Key_141079440& tKey)
{
    return ((unsigned int)tKey.y * 0x12740A5u) ^ ((unsigned int)tKey.z * 0x4F9FFB7u) ^ ((unsigned int)tKey.x * 0x466F45Du);
}

__forceinline Index_141079440 InsertImpl(HashSet_141079440* p, const Entry_141079440& tEntry)
{
    const unsigned int nMask = p->nCapacity - 1;
    unsigned int nSlot = Hash_141079440(tEntry.tKey) & nMask;
    unsigned int nStep = 0;
    const Entry_141079440* pSlot = &p->pEntries[nSlot];
    while (pSlot->nState >= 0)
    {
        if (pSlot->tKey == tEntry.tKey)
            return Index_141079440((int)nSlot);
        ++nStep;
        nSlot += nStep;
        nSlot &= nMask;
        pSlot = &p->pEntries[nSlot];
    }
    p->pEntries[nSlot] = tEntry;
    ++p->nCount;
    return Index_141079440((int)nSlot);
}

// 0x0000000141079440
Index_141079440 HashSet_141079440::Insert(const Entry_141079440& tEntry)
{
    return InsertImpl(this, tEntry);
}
