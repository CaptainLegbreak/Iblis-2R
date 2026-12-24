// Spatial hash set insert: finds the slot of a three-integer key, or takes the first free one for the entry and counts it.
struct Key_140FF5170
{
    int x;                                  // 0x00
    int y;                                  // 0x04
    int z;                                  // 0x08
};

__forceinline bool operator==(const Key_140FF5170& a, const Key_140FF5170& b)
{
    for (unsigned int i = 0; i < 3; ++i)
    {
        if ((&a.x)[i] != (&b.x)[i])
            return false;
    }
    return true;
}

struct Entry_140FF5170
{
    Key_140FF5170 tKey;                     // 0x00
    int nState;                             // 0x0C  negative: free
};

struct Index_140FF5170
{
    int nValue;

    __forceinline Index_140FF5170(int n) : nValue(n) {}
};

struct HashSet_140FF5170
{
    Entry_140FF5170* pEntries;              // 0x00
    unsigned int nCapacity;                 // 0x08
    unsigned int nCount;                    // 0x0C

    Index_140FF5170 Insert(const Entry_140FF5170& tEntry);
};

__forceinline unsigned int Hash_140FF5170(const Key_140FF5170& tKey)
{
    return ((unsigned int)tKey.y * 0x12740A5u) ^ ((unsigned int)tKey.z * 0x4F9FFB7u) ^ ((unsigned int)tKey.x * 0x466F45Du);
}

__forceinline Index_140FF5170 InsertImpl(HashSet_140FF5170* p, const Entry_140FF5170& tEntry)
{
    const unsigned int nMask = p->nCapacity - 1;
    unsigned int nSlot = Hash_140FF5170(tEntry.tKey) & nMask;
    unsigned int nStep = 0;
    const Entry_140FF5170* pSlot = &p->pEntries[nSlot];
    while (pSlot->nState >= 0)
    {
        if (pSlot->tKey == tEntry.tKey)
            return Index_140FF5170((int)nSlot);
        ++nStep;
        nSlot += nStep;
        nSlot &= nMask;
        pSlot = &p->pEntries[nSlot];
    }
    p->pEntries[nSlot] = tEntry;
    ++p->nCount;
    return Index_140FF5170((int)nSlot);
}

// 0x0000000140FF5170
Index_140FF5170 HashSet_140FF5170::Insert(const Entry_140FF5170& tEntry)
{
    return InsertImpl(this, tEntry);
}
