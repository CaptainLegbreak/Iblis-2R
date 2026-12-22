#include <string.h>

struct Allocator_140BCF100;

// A string with a 23-character local buffer. Bit 0 of the first word marks the local form; the rest of that word
// is the allocator.
struct String_140BCF100
{
    unsigned long long nTagged; // 0x00
    union
    {
        struct
        {
            char* pData;        // 0x08
            unsigned int nSize; // 0x10
        };
        struct
        {
            char aLocal[23];            // 0x08
            unsigned char nLocalRemain; // 0x1F
        };
    };

    bool IsLocal() const
    {
        return (nTagged & 1) != 0;
    }
    Allocator_140BCF100* GetAllocator() const
    {
        return IsLocal() ? (Allocator_140BCF100*)(nTagged & ~1ull) : (Allocator_140BCF100*)(nTagged & ~1ull);
    }
    const char* Data() const
    {
        return IsLocal() ? aLocal : pData;
    }
    unsigned int Size() const
    {
        return IsLocal() ? 23 - nLocalRemain : nSize;
    }

    void Assign(const char* pText, unsigned int nLength);   // 0x0000000140BCF100

    // Makes this the empty local string; the allocator stays.
    void Clear()
    {
        nTagged |= 1;
        aLocal[0] = 0;
        nLocalRemain = 23;
    }

    String_140BCF100(const String_140BCF100& tOther)
    {
        nTagged = (unsigned long long)tOther.GetAllocator();
        Clear();
        if (&tOther != this)
            Assign(tOther.Data(), tOther.Size());
    }
};

struct IAllocator_140B321E0;

struct Element_140B321E0
{
    int a00[0x0B];
};

struct Array_140B321E0
{
    IAllocator_140B321E0* pAllocator;       // 0x00
    Element_140B321E0* pData;               // 0x08
    unsigned int nSize;                     // 0x10
    unsigned int nCapacity;                 // 0x14

    Array_140B321E0(const Array_140B321E0& tOther);
};

void sub_0000000140B321E0(Array_140B321E0* pArray, unsigned int nMinCapacity);   // 0x0000000140B321E0

inline Array_140B321E0::Array_140B321E0(const Array_140B321E0& tOther)
{
    pAllocator = tOther.pAllocator;
    pData = nullptr;
    nSize = 0;
    nCapacity = 0;
    sub_0000000140B321E0(this, 0);
    if (&tOther != this)
    {
        sub_0000000140B321E0(this, tOther.nSize);
        Element_140B321E0* pBegin = pData;
        unsigned long long nCount = tOther.nSize;
        if (nCount)
            memcpy(pBegin, tOther.pData, nCount * sizeof(Element_140B321E0));
        pData = pBegin;
        nSize = tOther.nSize;
    }
}

struct Block_140B4A650
{
    int a00[5];
};

struct Record_140B4A650
{
    String_140BCF100 tName;                 // 0x00
    Block_140B4A650 tFirst;                 // 0x20
    Block_140B4A650 tSecond;                // 0x34
    String_140BCF100 tText;                 // 0x48
    Array_140B321E0 tItems;                 // 0x68

    Record_140B4A650(const Record_140B4A650& tOther);
};

// 0x0000000140B4A650
Record_140B4A650::Record_140B4A650(const Record_140B4A650& tOther)
    : tName(tOther.tName), tFirst(tOther.tFirst), tSecond(tOther.tSecond), tText(tOther.tText), tItems(tOther.tItems)
{
}
