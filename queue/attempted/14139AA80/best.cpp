#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_000000014005D060
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18

    // 0x000000014005D060
    String_000000014005D060(const String_000000014005D060& other);
};

struct Value_14081C560 {union {void* pointer;unsigned scalar;unsigned long long words[2];} payload;union{unsigned long long tag;struct{unsigned kind,padding;};};};
Value_14081C560* sub_000000014081C560(Value_14081C560* p,const Value_14081C560* q);   // 0x000000014081C560

struct VariantValue_14139AA80 : Value_14081C560
{
    VariantValue_14139AA80(const VariantValue_14139AA80& o)
    {
        payload.words[0] = 0;
        payload.words[1] = 0;
        tag = 0;
        sub_000000014081C560(this, &o);
    }
};

// A name and a variant value.
struct Entry_14139AA80
{
    String_000000014005D060 tName;              // 0x00
    VariantValue_14139AA80 tValue;              // 0x28
};

// An array of entries whose capacity word keeps a "storage not owned" flag in its top bit.
struct EntryArray_14139AA80
{
    Entry_14139AA80* pData;                     // 0x00
    unsigned long long nSize;                   // 0x08
    union
    {
        long long nRaw;                         // 0x10
        struct
        {
            unsigned long long nCapacity : 63;
            unsigned long long bNotOwned : 1;
        };
    };

    EntryArray_14139AA80(EntryArray_14139AA80&& tOther);
};

inline Entry_14139AA80* CopyRange_14139AA80(const Entry_14139AA80* pFirst, const Entry_14139AA80* pLast, Entry_14139AA80* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        new (pDest) Entry_14139AA80(*pFirst);
    return pDest;
}

// Move constructor: takes the other's storage when the other owns it, otherwise copies its entries into new storage.
// 0x000000014139AA80
EntryArray_14139AA80::EntryArray_14139AA80(EntryArray_14139AA80&& tOther) : pData(nullptr), nSize(0), nRaw(0)
{
    Entry_14139AA80* pBegin = tOther.pData;
    if (tOther.nRaw >= 0)
    {
        pData = pBegin;
        nSize = tOther.nSize;
        nCapacity = tOther.nCapacity;
        tOther.nCapacity = 0;
        tOther.pData = nullptr;
        tOther.nSize = 0;
        return;
    }
    Entry_14139AA80* pEnd = pBegin + tOther.nSize;
    unsigned long long nCount = pEnd - pBegin;
    Entry_14139AA80* pOut = (Entry_14139AA80*)sub_0000000140BB4BD0()->Allocate(nCount * sizeof(Entry_14139AA80), 16);
    pData = pOut;
    nRaw = nCount & 0x7FFFFFFFFFFFFFFFull;
    CopyRange_14139AA80(pBegin, pEnd, pOut);
    nSize = nCount;
}
