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


struct StringView_14008DAA0
{
    const char* pData;
    unsigned long long nSize;
};

struct OptionalId_140C007D0
{
    long long nValue;
    bool bHasValue;

    __forceinline OptionalId_140C007D0(const OptionalId_140C007D0& tSource)
    {
        bHasValue = tSource.bHasValue;
        if (bHasValue)
            nValue = tSource.nValue;
    }
};

struct OptionalString_140C007D0
{
    void* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bFixed : 1;
    char aInline[0x38];
    bool bHasValue;
};

struct Entry_140C007D0
{
    char _unk0x00[0x184];
    int nCount;
    bool bActive;
    char _unk0x189[0xCF];

    Entry_140C007D0(const StringView_14008DAA0& tName, const StringView_14008DAA0& tText, int nValue, const StringView_14008DAA0& tLabel, long long nKey, OptionalId_140C007D0 tId, const OptionalString_140C007D0& tComment);   // 0x0000000140C007D0
    // iblis: differs the caller passes the address of the source comment directly with no temporary copy
    Entry_140C007D0(Entry_140C007D0&& tOther);   // 0x0000000140C025A0
};

struct Object_140658140;
void sub_0000000140658140(Object_140658140* pThis);   // 0x0000000140658140

struct Vector_140C023D0
{
    Entry_140C007D0* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bFixed : 1;

    void Reserve(unsigned long long nCount);   // 0x0000000140C023D0

    void Append(Entry_140C007D0& tEntry)
    {
        unsigned long long nIndex = &tEntry - pData;
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        Entry_140C007D0* pNext = pData + nSize;
        Entry_140C007D0* pSource = nIndex < nSize ? pData + nIndex : &tEntry;
        new (pNext) Entry_140C007D0(static_cast<Entry_140C007D0&&>(*pSource));
        ++nSize;
    }
};

struct Manager;
Manager* sub_0000000140C062C0();   // 0x0000000140C062C0


struct Object_14008D240;
void sub_000000014008D240(Object_14008D240* pThis);   // 0x000000014008D240

struct Source_140C01260
{
    StringView_14008DAA0 tName;
    long long nCapacity;
    char _unk0x18[0x38];
    int nType;
    StringView_14008DAA0 tText;
    char _unk0x68[0x48];
    OptionalId_140C007D0 tId;
    char _unk0xC0[0x130];
    long long nKey;
};

struct List_140C01260
{
    Source_140C01260* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bFixed : 1;
};
void sub_0000000140C574F0(void* pSource, List_140C01260* pList);   // 0x0000000140C574F0

inline int MapType_140C01260(int nType)
{
    switch (nType)
    {
    case 0: return 0;
    case 1: return 1;
    case 2: return 2;
    case 3: return 3;
    }
    return 0;
}

// Convert the source records to named entries and append them to the destination vector.
// 0x0000000140C01260
void sub_0000000140C01260(Vector_140C023D0* pDest)
{
    List_140C01260 tList;
    tList.pData = nullptr;
    tList.nSize = 0;
    tList.nCapacity = 0;
    tList.bFixed = 0;
    sub_0000000140C574F0(reinterpret_cast<char*>(sub_0000000140C062C0()) + 0x5089E0, &tList);

    const auto nCount = tList.nSize;
    if (pDest->nCapacity - pDest->nSize < nCount)
        pDest->Reserve(pDest->nSize + nCount);

    auto pFirst = tList.pData;
    auto pEnd = pFirst + nCount;
    for (Source_140C01260* p = pFirst; p != pEnd; ++p)
    {
        OptionalString_140C007D0 tComment;
        tComment.bHasValue = false;

        OptionalId_140C007D0 tId(p->tId);
        Entry_140C007D0 tEntry(p->tName, p->tText, MapType_140C01260(p->nType), p->tName, p->nKey, tId, tComment);
        if (tComment.bHasValue && !tComment.bFixed)
        {
            auto pData = tComment.pData;
            sub_0000000140BB4BD0()->Free(pData);
        }

        pDest->Append(tEntry);
        sub_0000000140658140(reinterpret_cast<Object_140658140*>(&tEntry));
    }


    pFirst = tList.pData;
    for (Source_140C01260* p = pFirst; p != pEnd; ++p)
    {
        sub_000000014008D240(reinterpret_cast<Object_14008D240*>(&p->nType));
        if (p->nCapacity >= 0)
        {
            auto pData = p->tName.pData;
            sub_0000000140BB4BD0()->Free(const_cast<char*>(pData));
        }
    }

    if (!tList.bFixed)
    {
        void* pData = pFirst;
        sub_0000000140BB4BD0()->Free(pData);
    }
}
