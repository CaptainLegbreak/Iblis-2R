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

struct String_140C51510
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char szLocal[0x10];                     // 0x18

    String_140C51510(String_140C51510&& tOther);   // 0x000000014005D060
};

struct Block_140C51510
{
    unsigned long long an000[0xCB0 / 8];    // 0x000

    Block_140C51510(Block_140C51510&& tOther);   // 0x0000000140C0FBC0
};

struct Entry_140C51510
{
    String_140C51510 t000;                          // 0x000
    int n028;                               // 0x028
    unsigned char b02C;                     // 0x02C
    unsigned short n02E;                    // 0x02E
    unsigned char b030;                     // 0x030
    String_140C51510 t038;                          // 0x038
    unsigned long long n060;                // 0x060
    unsigned long long n068;                // 0x068
    unsigned char b070;                     // 0x070
    Block_140C51510 t078;                           // 0x078

    Entry_140C51510(Entry_140C51510&& o)
        : t000(static_cast<String_140C51510&&>(o.t000)), n028(o.n028), b02C(o.b02C), n02E(o.n02E), b030(o.b030),
          t038(static_cast<String_140C51510&&>(o.t038)), n060(o.n060), n068(o.n068), b070(o.b070), t078(static_cast<Block_140C51510&&>(o.t078))
    {
    }
    ~Entry_140C51510();   // 0x0000000140C49070
};

struct Vector_140C51510
{
    Entry_140C51510* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);
};

// Grows the array to hold at least nRequired elements.
// 0x0000000140C51510
void Vector_140C51510::Reserve(unsigned long long nRequired)
{
    if (nRequired > nCapacity)
    {
        unsigned long long nNew = nCapacity + nCapacity / 2;
        if (nNew < nRequired)
            nNew = nRequired;
        nCapacity = nNew;
        Entry_140C51510* pNew = (Entry_140C51510*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_140C51510), 0x10);
        Entry_140C51510* pOut = pNew;
        Entry_140C51510* pEnd = pData + nSize;
        for (Entry_140C51510* p = pData; p != pEnd; ++pOut, ++p)
            new (pOut) Entry_140C51510(static_cast<Entry_140C51510&&>(*p));
            pEnd = pData + nSize;
            for (Entry_140C51510* p = pData; p != pEnd; ++p)
                p->~Entry_140C51510();
            if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
        pData = pNew;
        bNotOwned = 0;
    }
}
