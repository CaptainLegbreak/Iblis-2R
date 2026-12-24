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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string with room for 0x3C characters inside it.
struct Name_140BFB190
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char szLocal[0x40];                     // 0x18

    Name_140BFB190()
    {
        nSize = 0;
        pData = szLocal;
        *pData = 0;
        nCapacity = 0x3C;
        bNotOwned = 1;
    }
    Name_140BFB190(Name_140BFB190&& tOther);   // 0x0000000140488540
};

// A string with room for 0x7C characters inside it.
struct Text_140BFB190
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char szLocal[0x80];                     // 0x18

    Text_140BFB190()
    {
        nSize = 0;
        pData = szLocal;
        *pData = 0;
        nCapacity = 0x7C;
        bNotOwned = 1;
    }
    Text_140BFB190(Text_140BFB190&& tOther);   // 0x0000000140488450
};

struct sub_0000000140BB3000_Entry
{
    Name_140BFB190 t00;                             // 0x00
    Text_140BFB190 t58;                             // 0x58
    unsigned long long nF0;   // 0xF0
    int nF8;   // 0xF8
    unsigned long long n100;   // 0x100
    int n108;   // 0x108
    int n10C;   // 0x10C
    int n110;   // 0x110
    int n114;   // 0x114
    int n118;   // 0x118
    int n11C;   // 0x11C
    bool b120;   // 0x120

    sub_0000000140BB3000_Entry() = default;
    sub_0000000140BB3000_Entry(sub_0000000140BB3000_Entry&& o)
        : t00(static_cast<Name_140BFB190&&>(o.t00)), t58(static_cast<Text_140BFB190&&>(o.t58)), nF0(o.nF0), nF8(o.nF8), n100(o.n100), n108(o.n108), n10C(o.n10C), n110(o.n110), n114(o.n114), n118(o.n118), n11C(o.n11C), b120(o.b120)
    {
    }
};
void sub_0000000140B903A0(sub_0000000140BB3000_Entry* pFirst, sub_0000000140BB3000_Entry* pLast);   // 0x0000000140B903A0

struct Vector_140BFB190
{
    sub_0000000140BB3000_Entry* pData;                         // 0x00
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
            sub_0000000140BB3000_Entry* pNew = (sub_0000000140BB3000_Entry*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(sub_0000000140BB3000_Entry), 8);
            sub_0000000140BB3000_Entry* pOut = pNew;
            sub_0000000140BB3000_Entry* pEnd = pData + nSize;
            for (sub_0000000140BB3000_Entry* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) sub_0000000140BB3000_Entry(static_cast<sub_0000000140BB3000_Entry&&>(*p));
            sub_0000000140B903A0(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    sub_0000000140BB3000_Entry& EmplaceBack();
};

// Appends an empty element and returns it.
// 0x0000000140BFB190
sub_0000000140BB3000_Entry& Vector_140BFB190::EmplaceBack()
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    sub_0000000140BB3000_Entry* pTo = pData + nSize;
    new (pTo) sub_0000000140BB3000_Entry();
    ++nSize;
    return *pTo;
}
