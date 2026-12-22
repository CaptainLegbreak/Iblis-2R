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

// A string with room for a short text inside itself, followed by the rest of the value; 0x1402C71E0 takes over another one.
struct Inner_1402C71E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aInline[0x3c0];                    // 0x18

    Inner_1402C71E0(Inner_1402C71E0&& other)
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000f;
        Take(static_cast<Inner_1402C71E0&&>(other));
    }
    ~Inner_1402C71E0()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
    }
    void Take(Inner_1402C71E0&& other);     // 0x00000001402C71E0
};

struct Key_1402C4830
{
    int nValue;
};

struct Entry_1402C4830
{
    Key_1402C4830 nKey;                               // 0x000
    Inner_1402C71E0 value;                  // 0x008

    Entry_1402C4830(Entry_1402C4830&& other)
        : nKey(other.nKey), value(static_cast<Inner_1402C71E0&&>(other.value))
    {
    }
};

struct Vector_1402C4830
{
    Entry_1402C4830* pData;                    // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);
};

// Grows the storage to hold at least nRequired elements (by half again at least).
// 0x00000001402C4830
void Vector_1402C4830::Reserve(unsigned long long nRequired)
{
    if (nRequired > nCapacity)
    {
        unsigned long long nNew = (nCapacity >> 1) + nCapacity;
        if (nNew < nRequired)
            nNew = nRequired;
        nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
            (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
        Entry_1402C4830* pNew = (Entry_1402C4830*)pfnAlloc(pAllocator, nNew * sizeof(Entry_1402C4830), 0x10);
        Entry_1402C4830* pDest = pNew;
        for (Entry_1402C4830* p = pData, *pEnd = pData + nSize; p != pEnd; ++pDest, ++p)
            new (pDest) Entry_1402C4830(static_cast<Entry_1402C4830&&>(*p));
        for (Entry_1402C4830* pEnd = pData + nSize, *p = pData; p != pEnd; ++p)
            p->~Entry_1402C4830();
        if (!bNotOwned)
        {
            Entry_1402C4830* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
        pData = pNew;
        bNotOwned = 0;
    }
}
