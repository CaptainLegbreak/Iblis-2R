#include <string.h>

struct Allocator_140B54510;

// A string with a 23-character local buffer. Bit 0 of the first word marks the local form; the rest of that word
// is the allocator.
struct String_140B54510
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
    Allocator_140B54510* GetAllocator() const
    {
        return IsLocal() ? (Allocator_140B54510*)(nTagged & ~1ull) : (Allocator_140B54510*)(nTagged & ~1ull);
    }
    const char* Data() const
    {
        return IsLocal() ? aLocal : pData;
    }
    unsigned int Size() const
    {
        return IsLocal() ? 23 - nLocalRemain : nSize;
    }

    void Assign(const char* pText, unsigned int nLength);   // 0x0000000140B54510

    // Makes this the empty local string; the allocator stays.
    void Clear()
    {
        nTagged |= 1;
        aLocal[0] = 0;
        nLocalRemain = 23;
    }

    String_140B54510(const String_140B54510& tOther)
    {
        nTagged = (unsigned long long)tOther.GetAllocator();
        Clear();
        if (&tOther != this)
            Assign(tOther.Data(), tOther.Size());
    }
};

struct IAllocator_140AB8220;

struct Element_140AB8220
{
    int a00[0x0B];
};

struct Array_140AB8220
{
    IAllocator_140AB8220* pAllocator;       // 0x00
    Element_140AB8220* pData;               // 0x08
    unsigned int nSize;                     // 0x10
    unsigned int nCapacity;                 // 0x14

    Array_140AB8220(const Array_140AB8220& tOther);
};

void sub_0000000140AB8220(Array_140AB8220* pArray, unsigned int nMinCapacity);   // 0x0000000140AB8220

inline Array_140AB8220::Array_140AB8220(const Array_140AB8220& tOther)
{
    pAllocator = tOther.pAllocator;
    pData = nullptr;
    nSize = 0;
    nCapacity = 0;
    sub_0000000140AB8220(this, 0);
    if (&tOther != this)
    {
        sub_0000000140AB8220(this, tOther.nSize);
        Element_140AB8220* pBegin = pData;
        unsigned long long nCount = tOther.nSize;
        if (nCount)
            memcpy(pBegin, tOther.pData, nCount * sizeof(Element_140AB8220));
        pData = pBegin;
        nSize = tOther.nSize;
    }
}

struct Block_140AD06F0
{
    int a00[5];
};

struct Record_140AD06F0
{
    String_140B54510 tName;                 // 0x00
    Block_140AD06F0 tFirst;                 // 0x20
    Block_140AD06F0 tSecond;                // 0x34
    String_140B54510 tText;                 // 0x48
    Array_140AB8220 tItems;                 // 0x68

    Record_140AD06F0(const Record_140AD06F0& tOther);
};

// 0x0000000140AD06F0
Record_140AD06F0::Record_140AD06F0(const Record_140AD06F0& tOther)
    : tName(tOther.tName), tFirst(tOther.tFirst), tSecond(tOther.tSecond), tText(tOther.tText), tItems(tOther.tItems)
{
}
