// iblis: std:c++17
typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
IAllocator* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Entry_0000000140639430
{
    int aData[0xA4 / 4];                    // 0x00
};

// Copy-constructs [pSource, pEnd) into the storage at pDest.
inline void CopyConstruct(Entry_0000000140639430* pDest, const Entry_0000000140639430* pSource, const Entry_0000000140639430* pEnd)
{
    for (; pSource != pEnd; ++pDest, ++pSource)
        new (pDest) Entry_0000000140639430(*pSource);
}

struct EntryArray_0000000140639430
{
    Entry_0000000140639430* pData;          // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;       // 0x10, set when the storage isn't the array's own

    // Fills the emptied array with copies of [pSource, pEnd), allocating new storage when needed.
    void AssignCopy(const Entry_0000000140639430* pSource, const Entry_0000000140639430* pEnd)
    {
        unsigned long long nCount = pEnd - pSource;
        if (nCount > nCapacity || !bNotOwned)
        {
            pData = (Entry_0000000140639430*)sub_0000000140BB4BD0()->Allocate(nCount * sizeof(Entry_0000000140639430), 0x10);
            bNotOwned = false;
            nCapacity = nCount;
        }

        CopyConstruct(pData, pSource, pEnd);
        nSize = nCount;
    }
};

// Moves an array into this one: takes over owned storage, or copies the entries when the source's storage isn't
// its own.
// 0x0000000140639430
void sub_0000000140639430(EntryArray_0000000140639430* pThis, EntryArray_0000000140639430* pOther)
{
    if (!pOther->bNotOwned)
    {
        pThis->pData = pOther->pData;
        pThis->bNotOwned = false;
        pThis->nSize = pOther->nSize;
        pThis->nCapacity = pOther->nCapacity;
        pOther->pData = nullptr;
        pOther->nSize = 0;
        pOther->nCapacity = 0;
        return;
    }

    pThis->nSize = 0;
    pThis->AssignCopy(pOther->pData, pOther->pData + pOther->nSize);
}
