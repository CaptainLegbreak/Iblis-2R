// iblis: std:c++17
#include <atomic>
#include <new>
#include <string.h>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Entry_1406377A0
{
    void* p00;                              // 0x00
    float f08;                              // 0x08
    float f0C;                              // 0x0C
    float f10;                              // 0x10
    float f14;                              // 0x14
    float f18;                              // 0x18
    float f1C;                              // 0x1C
    float f20;                              // 0x20
    int n24;                                // 0x24
    float f28;                              // 0x28
    float f2C;                              // 0x2C
    float f30;                              // 0x30
    float f34;                              // 0x34
    float f38;                              // 0x38
    float f3C;                              // 0x3C
    unsigned short n40;                     // 0x40
    struct Pair { unsigned short a; unsigned short b; 
        void Set(unsigned short x, unsigned short y)
        {
            a = x;
            b = y;
        }
    } t42;
    unsigned short n46;                     // 0x46
    unsigned short n48;                     // 0x48
    unsigned short n4A;                     // 0x4A
    unsigned char b4C;                      // 0x4C
    unsigned char b4D;                      // 0x4D
    unsigned char b4E;                      // 0x4E
    unsigned char b4F;                      // 0x4F
    int an50[3];                            // 0x50
    int an5C[41];                           // 0x5C

    Entry_1406377A0()
    {
        memset(&t42, 0, sizeof(t42));
        memset(an5C, 0, sizeof(an5C));
        p00 = nullptr;
        n40 = 1;
        t42.Set(0xFFFF, 0);
        f08 = 0.6f;
        f0C = 0.0f;
        f10 = 0.2f;
        f14 = 1.0f;
        f18 = 1.0f;
        f1C = 1.0f;
        f20 = 0.0f;
        n24 = 0;
        f28 = 1.0f;
        f2C = 0.0f;
        f30 = 0.32808399f;
        f34 = 3.402823466e+38f;
        f38 = 10.0f;
        f3C = 0.7f;
        n46 = 0;
        n48 = 0;
        n4A = 0xFFFF;
        b4C = 0;
        b4D = 1;
        b4E = 0;
        b4F = 0xFF;
        for (int i = 0; i < 3; ++i)
            an50[i] = 0;
    }
    Entry_1406377A0(Entry_1406377A0&& tOther);   // 0x0000000140620120
    ~Entry_1406377A0();   // 0x00000001406201D0
};

struct Vector_1406377A0
{
    Entry_1406377A0* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nRequired)
                nNew = nRequired;
            nCapacity = nNew;
            Entry_1406377A0* pNew = (Entry_1406377A0*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_1406377A0), 0x10);
            Entry_1406377A0* pOut = pNew;
            Entry_1406377A0* pEnd = pData + nSize;
            for (Entry_1406377A0* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_1406377A0(static_cast<Entry_1406377A0&&>(*p));
            pEnd = pData + nSize;
            for (Entry_1406377A0* p = pData; p != pEnd; ++p)
                p->~Entry_1406377A0();
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    Entry_1406377A0& EmplaceBack();
};

// Appends a default element and returns it.
// 0x00000001406377A0
Entry_1406377A0& Vector_1406377A0::EmplaceBack()
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_1406377A0* pTo = pData + nSize;
    new (pTo) Entry_1406377A0();
    ++nSize;
    return *pTo;
}
