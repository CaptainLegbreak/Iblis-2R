#include <atomic>
#include <cstring>
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Entry_1400BC660
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08

    void Release();   // 0x0000000140663DD0
    Entry_1400BC660(Entry_1400BC660&& tOther) : p00(nullptr), p08(nullptr)
    {
        Release();
        p00 = tOther.p00;
        p08 = tOther.p08;
        tOther.p00 = nullptr;
        tOther.p08 = nullptr;
    }
};

struct Vector_00000001400BC660
{
    Entry_1400BC660* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);
};

// Grows the vector to hold at least nRequired elements: copies them into a new block, then destroys the old ones.
// 0x00000001400BC660
void Vector_00000001400BC660::Reserve(unsigned long long nRequired)
{
    if (nRequired > nCapacity)
    {
        unsigned long long nNew = nCapacity + nCapacity / 2;
        if (nNew < nRequired)
            nNew = nRequired;
        nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
            (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
        Entry_1400BC660* pNew = (Entry_1400BC660*)pfnAllocate(pAllocator, nNew * sizeof(Entry_1400BC660), 16);
        Entry_1400BC660* pOut = pNew;
        Entry_1400BC660* pEnd = pData + nSize;
        for (Entry_1400BC660* p = pData; p != pEnd; ++p, ++pOut)
            new (pOut) Entry_1400BC660(static_cast<Entry_1400BC660&&>(*p));
        pEnd = pData + nSize;
        for (Entry_1400BC660* p = pData; p != pEnd; ++p)
            p->Release();
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
        pData = pNew;
        bNotOwned = 0;
    }
}
