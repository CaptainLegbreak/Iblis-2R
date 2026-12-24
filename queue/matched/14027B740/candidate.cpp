#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string with room for a short text inside itself, followed by the rest of the value; 0x14027DE10 takes over another one.
struct Inner_14027DE10
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aInline[0x348];                    // 0x18

    Inner_14027DE10(Inner_14027DE10&& other)
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000f;
        Take(static_cast<Inner_14027DE10&&>(other));
    }
    ~Inner_14027DE10()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
    void Take(Inner_14027DE10&& other);     // 0x000000014027DE10
};

struct Key_14027B740
{
    int nValue;
};

struct Entry_14027B740
{
    Key_14027B740 nKey;                               // 0x000
    Inner_14027DE10 value;                  // 0x008

    Entry_14027B740(Entry_14027B740&& other)
        : nKey(other.nKey), value(static_cast<Inner_14027DE10&&>(other.value))
    {
    }
};

struct Vector_14027B740
{
    Entry_14027B740* pData;                    // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);
};

// Grows the storage to hold at least nRequired elements (by half again at least).
// 0x000000014027B740
void Vector_14027B740::Reserve(unsigned long long nRequired)
{
    if (nRequired > nCapacity)
    {
        unsigned long long nNew = (nCapacity >> 1) + nCapacity;
        if (nNew < nRequired)
            nNew = nRequired;
        nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
            (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
        Entry_14027B740* pNew = (Entry_14027B740*)pfnAlloc(pAllocator, nNew * sizeof(Entry_14027B740), 0x10);
        Entry_14027B740* pDest = pNew;
        for (Entry_14027B740* p = pData, *pEnd = pData + nSize; p != pEnd; ++pDest, ++p)
            new (pDest) Entry_14027B740(static_cast<Entry_14027B740&&>(*p));
        for (Entry_14027B740* pEnd = pData + nSize, *p = pData; p != pEnd; ++p)
            p->~Entry_14027B740();
        if (!bNotOwned)
        {
            Entry_14027B740* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
        pData = pNew;
        bNotOwned = 0;
    }
}
