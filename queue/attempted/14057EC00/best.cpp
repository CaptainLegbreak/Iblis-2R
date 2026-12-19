// iblis: std:c++17
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
IAllocator* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct RefCounted_000000014057EC00
{
    char unk0x00[0xC4];
    volatile long nRefCount;                // 0xC4
};

struct RefPtr_000000014057EC00
{
    RefCounted_000000014057EC00* pObject;   // 0x00

    RefPtr_000000014057EC00(const RefPtr_000000014057EC00& other)
        : pObject(other.pObject)
    {
        if (pObject)
            _InterlockedExchangeAdd(&pObject->nRefCount, 1);
    }
};

struct Entry_000000014057EC00
{
    unsigned long long nKey;                // 0x00
    RefPtr_000000014057EC00 tRef;           // 0x08
};

struct EntryArray_000000014057EC00
{
    Entry_000000014057EC00* pData;          // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;       // 0x10, set when the storage isn't the array's own

    // Fills the emptied array with copies of [pSource, pEnd), allocating new storage when needed.
    void AssignCopy(const Entry_000000014057EC00* pSource, const Entry_000000014057EC00* pEnd)
    {
        unsigned long long nCount = pEnd - pSource;
        if (nCount > nCapacity || !bNotOwned)
        {
            pData = (Entry_000000014057EC00*)sub_0000000140BB4BD0()->Allocate(nCount * sizeof(Entry_000000014057EC00), 0x10);
            bNotOwned = false;
            nCapacity = nCount;
        }

        Entry_000000014057EC00* pDest = pData;
        for (; pSource != pEnd; ++pDest, ++pSource)
            new (pDest) Entry_000000014057EC00(*pSource);
        nSize = nCount;
    }

    // Takes over another array's storage, leaving it empty.
    void TakeStorage(EntryArray_000000014057EC00* pOther)
    {
        pData = pOther->pData;
        bNotOwned = false;
        nSize = pOther->nSize;
        nCapacity = pOther->nCapacity;
        pOther->pData = nullptr;
        pOther->nSize = 0;
        pOther->nCapacity = 0;
    }
};

// Moves an array into this one: takes over owned storage, or copies the entries (taking new references) when the
// source's storage isn't its own.
// 0x000000014057EC00
void sub_000000014057EC00(EntryArray_000000014057EC00* pThis, EntryArray_000000014057EC00* pOther)
{
    if (!pOther->bNotOwned)
    {
        pThis->TakeStorage(pOther);
        return;
    }

    pThis->nSize = 0;
    pThis->AssignCopy(pOther->pData, pOther->pData + pOther->nSize);
}
