// iblis: std:c++17
#include <atomic>
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A link of an intrusive list: the next link and the pointer that points at this one.
struct Link_1405F8E20
{
    Link_1405F8E20* pNext;                          // 0x00
    Link_1405F8E20** ppPrev;                        // 0x08

    Link_1405F8E20(Link_1405F8E20&& o)
    {
        ppPrev = o.ppPrev;
        pNext = o.pNext;
        if (ppPrev)
            *ppPrev = this;
        if (pNext)
            pNext->ppPrev = &pNext;
        o.ppPrev = nullptr;
        o.pNext = nullptr;
    }
    ~Link_1405F8E20()
    {
        if (pNext)
        {
            *ppPrev = pNext;
            pNext->ppPrev = ppPrev;
        }
        ppPrev = nullptr;
        pNext = nullptr;
    }
};

struct Entry_1405F8E20
{
    unsigned long long n00;                 // 0x00
    int n08;                                // 0x08
    unsigned short n0C;                     // 0x0C
    int n10;                                // 0x10
    int n14;                                // 0x14
    int n18;                                // 0x18
    unsigned char b1C;                      // 0x1C
    int n20;                                // 0x20
    int n24;                                // 0x24
    union                                   // 0x28, an implicit copy copies every member in turn
    {
        unsigned long long n28;
        void* p28;
        const char* sz28;
        const int* q28;
    };
    unsigned long long n30;                 // 0x30
    unsigned long long n38;                 // 0x38
    int n40;                                // 0x40
    Link_1405F8E20 tLink;                           // 0x48
};

struct Vector_1405F8E20
{
    Entry_1405F8E20* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);
};

// Grows the array to hold at least nRequired elements.
// 0x00000001405F8E20
void Vector_1405F8E20::Reserve(unsigned long long nRequired)
{
    if (nRequired > nCapacity)
    {
        unsigned long long nNew = nCapacity + nCapacity / 2;
        if (nNew < nRequired)
            nNew = nRequired;
        nCapacity = nNew;
        Entry_1405F8E20* pNew = (Entry_1405F8E20*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_1405F8E20), 0x10);
        Entry_1405F8E20* pOut = pNew;
        Entry_1405F8E20* pEnd = pData + nSize;
        for (Entry_1405F8E20* p = pData; p != pEnd; ++pOut, ++p)
            new (pOut) Entry_1405F8E20(static_cast<Entry_1405F8E20&&>(*p));
            pEnd = pData + nSize;
            for (Entry_1405F8E20* p = pData; p != pEnd; ++p)
                p->~Entry_1405F8E20();
            if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
        pData = pNew;
        bNotOwned = 0;
    }
}
