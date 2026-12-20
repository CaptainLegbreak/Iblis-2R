struct Object_140F0E000
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Release();
};

struct Array_1407E61B0
{
    Object_140F0E000** pData;               // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    bool Grow(unsigned int nNewSize);
};
bool sub_00000001407E61B0(Array_1407E61B0* pArray, unsigned int nCount);   // 0x00000001407E61B0

inline bool Array_1407E61B0::Grow(unsigned int nNewSize)
{
    unsigned int nOldSize = nSize;
    if (nNewSize > nOldSize)
    {
        unsigned int nCount;
        if (!nCapacity)
            nCount = nNewSize;
        else if (nNewSize > nCapacity)
        {
            if (!nNewSize)
                nCount = 8;
            else
            {
                nCount = nNewSize + 8 + (nNewSize >> 1);
                if (nCount < nNewSize)
                    return false;
            }
        }
        else
            goto construct;
        if (!sub_00000001407E61B0(this, nCount))
            return false;
    construct:
        nSize = nNewSize;
        for (unsigned int i = nOldSize; i < nSize; ++i)
            pData[i] = nullptr;
    }
    return true;
}

struct List_140F0E000
{
    unsigned int nCount;                    // 0x00
    Array_1407E61B0 tSlots;                 // 0x08
};

// Sets the number of live objects: grows the slot array (new slots cleared) as needed, then releases the
// objects past the new count.
// 0x0000000140F0E000
bool sub_0000000140F0E000(List_140F0E000* pList, unsigned int nCount)
{
    unsigned int nSize = pList->tSlots.nSize;
    if (nCount > nSize)
    {
        if (!pList->tSlots.Grow(nCount))
            return false;
    }
    unsigned int nOldCount = pList->nCount;
    pList->nCount = nCount;
    for (unsigned int i = nCount; i < nOldCount; ++i)
        pList->tSlots.pData[i]->Release();
    return true;
}
