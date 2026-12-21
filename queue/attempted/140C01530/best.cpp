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


struct Source_140C01530
{
    StringView_14008DAA0 tName;
    char _unk0x10[0x18];
    OptionalString_140C007D0 tComment;
    long long nKey;
    int nType;
    StringView_14008DAA0 tText;
    char _unk0xA0[0x48];
    OptionalId_140C007D0 tId;
    char _unk0xF8[0x128];
    int nCount;
    bool bHasCount;
};

struct Element_1406AEC90;
void sub_00000001406AEC90(Element_1406AEC90* pFirst, Element_1406AEC90* pLast);   // 0x00000001406AEC90

struct List_140C01530
{
    Source_140C01530* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bFixed : 1;
};
void sub_0000000140C0F100(void* pSource, List_140C01530* pList);   // 0x0000000140C0F100

inline int MapType_140C01530(int nType)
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
// 0x0000000140C01530
void sub_0000000140C01530(Vector_140C023D0* pDest)
{
    List_140C01530 tList;
    tList.pData = nullptr;
    tList.nSize = 0;
    tList.nCapacity = 0;
    tList.bFixed = 0;
    sub_0000000140C0F100(reinterpret_cast<char*>(sub_0000000140C062C0()) + 0x5089B0, &tList);

    const auto nCount = tList.nSize;
    if (pDest->nCapacity - pDest->nSize < nCount)
        pDest->Reserve(pDest->nSize + nCount);

    auto pFirst = tList.pData;
    auto pEnd = pFirst + nCount;
    for (Source_140C01530* p = pFirst; p != pEnd; ++p)
    {

        const bool bHasCount = p->bHasCount;
        OptionalId_140C007D0 tId(p->tId);
        Entry_140C007D0 tEntry(p->tName, p->tText, MapType_140C01530(p->nType), p->tName, p->nKey, tId, p->tComment);

        if (bHasCount)
        {
            if (tEntry.bActive)
                tEntry.nCount = p->nCount;
            else
            {
                tEntry.nCount = p->nCount;
                tEntry.bActive = true;
            }
        }
        else
            tEntry.bActive = false;

        pDest->Append(tEntry);
        sub_0000000140658140(reinterpret_cast<Object_140658140*>(&tEntry));
    }

    sub_00000001406AEC90(reinterpret_cast<Element_1406AEC90*>(pFirst), reinterpret_cast<Element_1406AEC90*>(pEnd));

    if (!tList.bFixed)
    {
        void* pData = pFirst;
        sub_0000000140BB4BD0()->Free(pData);
    }
}
