#include <cstring>
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Buffer_140209970
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    Buffer_140209970() : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0) {}
};
struct Entry_140209970
{
    Buffer_140209970 tFirst;                // 0x00
    Buffer_140209970 tSecond;               // 0x18
};
void sub_0000000140209970(Entry_140209970* pFirst, Entry_140209970* pLast);   // 0x0000000140209970

struct Array_1402755C0
{
    Entry_140209970* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Entry_140209970* Begin() { return pData; }
    Entry_140209970* End() { return pData + nSize; }
    __forceinline void Erase(Entry_140209970* pFirst, Entry_140209970* pLast);
    __forceinline void ResizeTo(unsigned long long nNewSize);
};
void sub_00000001402755C0(Array_1402755C0* pArray, Entry_140209970* pTo);   // 0x00000001402755C0

// Drops the entries from pFirst to the end.
__forceinline void Array_1402755C0::Erase(Entry_140209970* pFirst, Entry_140209970* pLast)
{
    if (pFirst != pLast)
    {
        sub_0000000140209970(pFirst, pLast);
        nSize = pFirst - pData;
    }
}
__forceinline void Array_1402755C0::ResizeTo(unsigned long long nNewSize)
{
    if (nNewSize < nSize)
    {
        {
            Entry_140209970* const& pEnd = End();
            Erase(Begin() + nNewSize, pEnd);
        }
        return;
    }
    if (nNewSize <= nSize)
        return;
    if (nNewSize > nCapacity)
    {
        unsigned long long nGrown = (nCapacity >> 1) + nCapacity;
        if (nGrown < nNewSize)
            nGrown = nNewSize;
        nCapacity = nGrown;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
            (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
        Entry_140209970* pNew = (Entry_140209970*)pfnAllocate(pAllocator, nGrown * sizeof(Entry_140209970), 16);
        sub_00000001402755C0(this, pNew);
        pData = pNew;
        bNotOwned = 0;
    }
    for (Entry_140209970 *p = pData + nSize, *pEnd = pData + nNewSize; p != pEnd; ++p)
        new (p) Entry_140209970();
    nSize = nNewSize;
}

// Sets the array's size to 17 entries: destroys the entries past that, or grows (by half again at least) and adds
// empty ones.
// 0x0000000140274BF0
void sub_0000000140274BF0(Array_1402755C0* pArray)
{
    pArray->ResizeTo(17);
}
