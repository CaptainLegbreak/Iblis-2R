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

// A 0xB8-byte element led by a string whose storage it owns unless the capacity is negative; 0x14007E2E0 moves it.
struct sub_000000014007E2E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aRest[0xA0];

    sub_000000014007E2E0(sub_000000014007E2E0&& other);   // 0x000000014007E2E0
    // iblis: differs its move constructor; verified as a function returning the element
    ~sub_000000014007E2E0()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

// The vector's 0x128-byte entry: what 0x14007E2E0 moves (0x118 bytes, led by its string), then two 64-bit values.
struct Entry_140B87660
{
    char* pData;                            // 0x000
    unsigned long long nSize;               // 0x008
    long long nCapacity;                    // 0x010
    char aRest[0x118 - 0x018];
    unsigned long long n118;                // 0x118
    unsigned long long n120;                // 0x120

    Entry_140B87660(Entry_140B87660&& other)
    {
        new (static_cast<void*>(this)) sub_000000014007E2E0(reinterpret_cast<sub_000000014007E2E0&&>(other));
        n118 = other.n118;
        n120 = other.n120;
    }
    ~Entry_140B87660()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Vector_140B87660
{
    Entry_140B87660* pData;                    // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);
};

// Grows the storage to hold at least nRequired elements (by half again at least).
// 0x0000000140B87660
void Vector_140B87660::Reserve(unsigned long long nRequired)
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
        Entry_140B87660* pNew = (Entry_140B87660*)pfnAlloc(pAllocator, nNew * sizeof(Entry_140B87660), 0x10);
        Entry_140B87660* pDest = pNew;
        for (Entry_140B87660* p = pData, *pEnd = pData + nSize; p != pEnd; ++pDest, ++p)
            new (pDest) Entry_140B87660(static_cast<Entry_140B87660&&>(*p));
        for (Entry_140B87660* pEnd = pData + nSize, *p = pData; p != pEnd; ++p)
            p->~Entry_140B87660();
        if (!bNotOwned)
        {
            Entry_140B87660* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
        pData = pNew;
        bNotOwned = 0;
    }
}
