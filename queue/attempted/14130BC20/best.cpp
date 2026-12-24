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

struct String_000000014005D040
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18

    // 0x000000014005D040
    String_000000014005D040(const String_000000014005D040& other);
};

struct Value_1407AB440 {union {void* pointer;unsigned scalar;unsigned long long words[2];} payload;union{unsigned long long tag;struct{unsigned kind,padding;};};};
Value_1407AB440* sub_00000001407AB440(Value_1407AB440* p,const Value_1407AB440* q);   // 0x00000001407AB440

struct VariantValue_14130BC20 : Value_1407AB440
{
    VariantValue_14130BC20(const VariantValue_14130BC20& o)
    {
        payload.words[0] = 0;
        payload.words[1] = 0;
        tag = 0;
        sub_00000001407AB440(this, &o);
    }
};

// A name and a variant value.
struct Entry_14130BC20
{
    String_000000014005D040 tName;              // 0x00
    VariantValue_14130BC20 tValue;              // 0x28
};

// An array of entries whose capacity word keeps a "storage not owned" flag in its top bit.
struct EntryArray_14130BC20
{
    Entry_14130BC20* pData;                     // 0x00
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

    EntryArray_14130BC20(EntryArray_14130BC20&& tOther);
};

inline Entry_14130BC20* CopyRange_14130BC20(const Entry_14130BC20* pFirst, const Entry_14130BC20* pLast, Entry_14130BC20* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        new (pDest) Entry_14130BC20(*pFirst);
    return pDest;
}

// Move constructor: takes the other's storage when the other owns it, otherwise copies its entries into new storage.
// 0x000000014130BC20
EntryArray_14130BC20::EntryArray_14130BC20(EntryArray_14130BC20&& tOther) : pData(nullptr), nSize(0), nRaw(0)
{
    Entry_14130BC20* pBegin = tOther.pData;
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
    Entry_14130BC20* pEnd = pBegin + tOther.nSize;
    unsigned long long nCount = pEnd - pBegin;
    Entry_14130BC20* pOut = (Entry_14130BC20*)sub_0000000140B3AC60()->Allocate(nCount * sizeof(Entry_14130BC20), 16);
    pData = pOut;
    nRaw = nCount & 0x7FFFFFFFFFFFFFFFull;
    CopyRange_14130BC20(pBegin, pEnd, pOut);
    nSize = nCount;
}
