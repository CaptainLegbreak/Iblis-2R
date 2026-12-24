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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_140750290;
void sub_000000014005CEA0(String_140750290* pString, unsigned long long nRequired);   // 0x000000014005CEA0
// iblis: differs the same object seen through this vector element

// A string with room for 0x103 characters inside it.
struct String_140750290
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char szLocal[0x108];                    // 0x18

    __forceinline String_140750290(String_140750290&& tOther)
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
            sub_000000014005CEA0(this, n);
            if (n)
                memcpy(pData, pText, n);
            pData[n] = 0;
            nSize = n;
        }
    }
};

struct Tail_140750290
{
    unsigned long long an00[0x38 / 8];      // 0x00

    Tail_140750290(Tail_140750290&& tOther);   // 0x00000001401F2C90
};

struct Entry_140750080
{
    String_140750290 t000;                          // 0x000
    Tail_140750290 t120;                            // 0x120

    __forceinline Entry_140750080(Entry_140750080&& o) : t000(static_cast<String_140750290&&>(o.t000)), t120(static_cast<Tail_140750290&&>(o.t120)) {}
};
void sub_0000000140750080(Entry_140750080* pFirst, Entry_140750080* pLast);   // 0x0000000140750080

struct Array_14152B2F0
{
    Entry_140750080* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

};

extern Array_14152B2F0 g_0000000141C1A600;   // 0x0000000141C1A600

// Grows the array to hold at least nRequired elements.
// 0x0000000140750290
void sub_0000000140750290(void* pUnused, unsigned long long nRequired)
{
    Array_14152B2F0* pThis = (Array_14152B2F0*)pUnused;
    pThis = &g_0000000141C1A600;
    Array_14152B2F0& tVector = *pThis;
    if (nRequired > tVector.nCapacity)
    {
        unsigned long long nNew = tVector.nCapacity + tVector.nCapacity / 2;
        if (nNew < nRequired)
            nNew = nRequired;
        tVector.nCapacity = nNew;
        Entry_140750080* pNew = (Entry_140750080*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Entry_140750080), 0x10);
        Entry_140750080* pOut = pNew;
        Entry_140750080* pEnd = tVector.pData + tVector.nSize;
        for (Entry_140750080* p = tVector.pData; p != pEnd; ++pOut, ++p)
            new (pOut) Entry_140750080(static_cast<Entry_140750080&&>(*p));
            sub_0000000140750080(tVector.pData, tVector.pData + tVector.nSize);
            if (!tVector.bNotOwned)
        {
            void* pMemory = tVector.pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
        tVector.pData = pNew;
        tVector.bNotOwned = 0;
    }
}
