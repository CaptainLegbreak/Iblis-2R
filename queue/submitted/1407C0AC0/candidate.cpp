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

struct String_1407C0AC0;
void sub_000000014005CEC0(String_1407C0AC0* pString, unsigned long long nRequired);   // 0x000000014005CEC0
// iblis: differs the same object seen through this vector element

// A string with room for 0x103 characters inside it.
struct String_1407C0AC0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char szLocal[0x108];                    // 0x18

    __forceinline String_1407C0AC0(String_1407C0AC0&& tOther)
    {
        nSize = 0;
        pData = szLocal;
        nCapacity = 15;
        bNotOwned = 1;
        *pData = 0;
        char* pText = tOther.pData;
        if (!tOther.bNotOwned)
        {
            pData = pText;
            bNotOwned = 0;
            nSize = tOther.nSize;
            nCapacity = tOther.nCapacity;
            tOther.nCapacity = 0x103;
            tOther.bNotOwned = 1;
        }
        else
        {
            unsigned long long n = tOther.nSize;
            nCapacity = 0x103;
            sub_000000014005CEC0(this, n);
            if (n)
                memcpy(pData, pText, n);
            pData[n] = 0;
            nSize = n;
        }
    }
};

struct Tail_1407C0AC0
{
    unsigned long long an00[0x38 / 8];      // 0x00

    Tail_1407C0AC0(Tail_1407C0AC0&& tOther);   // 0x0000000140237940
};

struct Entry_1407C08B0
{
    String_1407C0AC0 t000;                          // 0x000
    Tail_1407C0AC0 t120;                            // 0x120

    __forceinline Entry_1407C08B0(Entry_1407C08B0&& o) : t000(static_cast<String_1407C0AC0&&>(o.t000)), t120(static_cast<Tail_1407C0AC0&&>(o.t120)) {}
};
void sub_00000001407C08B0(Entry_1407C08B0* pFirst, Entry_1407C08B0* pLast);   // 0x00000001407C08B0

struct Vector_1407C0AC0
{
    Entry_1407C08B0* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

};

extern Vector_1407C0AC0 g_0000000141D09800;   // 0x0000000141D09800
// iblis: differs the same object seen through this vector element

// Grows the array to hold at least nRequired elements.
// 0x00000001407C0AC0
void sub_00000001407C0AC0(void* pUnused, unsigned long long nRequired)
{
    Vector_1407C0AC0* pThis = (Vector_1407C0AC0*)pUnused;
    pThis = &g_0000000141D09800;
    Vector_1407C0AC0& tVector = *pThis;
    if (nRequired > tVector.nCapacity)
    {
        unsigned long long nNew = tVector.nCapacity + tVector.nCapacity / 2;
        if (nNew < nRequired)
            nNew = nRequired;
        tVector.nCapacity = nNew;
        Entry_1407C08B0* pNew = (Entry_1407C08B0*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_1407C08B0), 0x10);
        Entry_1407C08B0* pOut = pNew;
        Entry_1407C08B0* pEnd = tVector.pData + tVector.nSize;
        for (Entry_1407C08B0* p = tVector.pData; p != pEnd; ++pOut, ++p)
            new (pOut) Entry_1407C08B0(static_cast<Entry_1407C08B0&&>(*p));
            sub_00000001407C08B0(tVector.pData, tVector.pData + tVector.nSize);
            if (!tVector.bNotOwned)
        {
            void* pMemory = tVector.pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
        tVector.pData = pNew;
        tVector.bNotOwned = 0;
    }
}
