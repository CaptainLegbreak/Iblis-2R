// iblis: std:c++17
// Turns each source entry into a message value (one per entry; filled only when its three ids are set and the kind fits a byte), queues them with the callback, then frees the list.
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
typedef unsigned long long size_t;

struct IAllocator_415AEB00;
struct IAllocatorVtbl_85FD60
{
    void* pSlots[4];
    void (*Free)(IAllocator_415AEB00* pThis, void* pMemory);
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_85FD60* pVtbl;
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Value_1410ED3D0
{
    virtual void* Destroy(unsigned int nFlags);
    void* p08;                         // 0x08
    unsigned int aHasBits[1];          // 0x10
    int nCachedSize;                   // 0x14
    unsigned long long nId;            // 0x18
    unsigned long long nOwner;         // 0x20
};

struct ValueSpan_1410F3B00
{
    const Value_1410ED3D0* pData;
    unsigned long long nCount;
};

struct ValueVector_1410EFBA0
{
    Value_1410ED3D0* pData = nullptr;            // 0x00
    unsigned long long nSize = 0;                 // 0x08
    union
    {
        unsigned long long nRaw = 0;              // 0x10
        struct
        {
            unsigned long long nCapacity : 63;
            unsigned long long bNotOwned : 1;
        };
    };

    ~ValueVector_1410EFBA0()
    {
        Value_1410ED3D0* pBegin = pData;
        for (Value_1410ED3D0* p = pBegin, *pEnd = pBegin + nSize; p != pEnd; ++p)
            p->Destroy(0);
        if (!bNotOwned)
        {
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            pAllocator->pVtbl->Free(pAllocator, pBegin);
        }
    }
};

Value_1410ED3D0* sub_00000001410F4660(ValueVector_1410EFBA0* pValues);   // 0x00000001410F4660

union Id_1410EFBA0
{
    unsigned long long nRaw;
    struct
    {
        unsigned long long nValue : 56;
        unsigned long long nType : 8;
    };
};

struct Source_1410EFBA0
{
    char unk0x00[0x18];
    unsigned int nOwner;               // 0x18
    unsigned int nLow;                 // 0x1C
    unsigned int nKind;                // 0x20
    char unk0x24[0x04];
};

struct SourceSpan_1410EFBA0
{
    const Source_1410EFBA0* pData;
    unsigned long long nCount;
};

struct Function_14008F8C0;

struct Owner_1410EF910
{
    void sub_00000001410EF910(const ValueSpan_1410F3B00& tValues, const Function_14008F8C0& tCallback);   // 0x00000001410EF910
    void sub_00000001410EFBA0(const SourceSpan_1410EFBA0& tSources, const Function_14008F8C0& tCallback);
};

// 0x00000001410EFBA0
void Owner_1410EF910::sub_00000001410EFBA0(const SourceSpan_1410EFBA0& tSources, const Function_14008F8C0& tCallback)
{
    ValueVector_1410EFBA0 tValues;
    for (const Source_1410EFBA0* pSource = tSources.pData, *pEnd = tSources.pData + tSources.nCount; pSource != pEnd; ++pSource)
    {
        Value_1410ED3D0* pValue = sub_00000001410F4660(&tValues);
        const unsigned int nKind = pSource->nKind;
        if ((nKind & 0xFFFFFF00) == 0 && nKind != 0 && pSource->nLow != 0 && pSource->nOwner != 0)
        {
            Id_1410EFBA0 tId;
            tId.nValue = ((unsigned long long)nKind << 32) | pSource->nLow;
            tId.nType = 2;
            pValue->aHasBits[0] |= 2;
            pValue->nOwner = pSource->nOwner;
            pValue->aHasBits[0] |= 1;
            pValue->nId = tId.nRaw;
        } { void* q_; if (pValue->aHasBits) q_ = 0; else q_ = (void*)(pValue->aHasBits); if (q_) { _ReadWriteBarrier(); } }
    }
    sub_00000001410EF910(*(const ValueSpan_1410F3B00*)&tValues, tCallback);
}
