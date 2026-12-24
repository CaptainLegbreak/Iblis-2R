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


struct StringView_14007E3B0
{
    const char* pData;
    unsigned long long nSize;
};

struct OptionalId_140B85BE0
{
    long long nValue;
    bool bHasValue;

    __forceinline OptionalId_140B85BE0(const OptionalId_140B85BE0& tSource)
    {
        bHasValue = tSource.bHasValue;
        if (bHasValue)
            nValue = tSource.nValue;
    }
};

struct OptionalString_140B85BE0
{
    void* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bFixed : 1;
    char aInline[0x38];
    bool bHasValue;
};

struct Entry_140B85BE0
{
    char _unk0x00[0x184];
    int nCount;
    bool bActive;
    char _unk0x189[0xCF];

    Entry_140B85BE0(const StringView_14007E3B0& tName, const StringView_14007E3B0& tText, int nValue, const StringView_14007E3B0& tLabel, long long nKey, OptionalId_140B85BE0 tId, const OptionalString_140B85BE0& tComment);   // 0x0000000140B85BE0
    // iblis: differs the caller passes the address of the source comment directly with no temporary copy
    Entry_140B85BE0(Entry_140B85BE0&& tOther);   // 0x0000000140B879B0
};

struct Object_1405E8800;
void sub_00000001405E8800(Object_1405E8800* pThis);   // 0x00000001405E8800

struct Vector_140B877E0
{
    Entry_140B85BE0* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bFixed : 1;

    void Reserve(unsigned long long nCount);   // 0x0000000140B877E0

    void Append(Entry_140B85BE0& tEntry)
    {
        unsigned long long nIndex = &tEntry - pData;
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        Entry_140B85BE0* pNext = pData + nSize;
        Entry_140B85BE0* pSource = nIndex < nSize ? pData + nIndex : &tEntry;
        new (pNext) Entry_140B85BE0(static_cast<Entry_140B85BE0&&>(*pSource));
        ++nSize;
    }
};

struct Manager;
Manager* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0


struct Source_140B86940
{
    StringView_14007E3B0 tName;
    char _unk0x10[0x18];
    OptionalString_140B85BE0 tComment;
    long long nKey;
    int nType;
    StringView_14007E3B0 tText;
    char _unk0xA0[0x48];
    OptionalId_140B85BE0 tId;
    char _unk0xF8[0x128];
    int nCount;
    bool bHasCount;
};

struct Element_14063F490;
void sub_000000014063F490(Element_14063F490* pFirst, Element_14063F490* pLast);   // 0x000000014063F490

struct List_140B86940
{
    Source_140B86940* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bFixed : 1;
};
void sub_0000000140B94440(void* pSource, List_140B86940* pList);   // 0x0000000140B94440

inline int MapType_140B86940(int nType)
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
// 0x0000000140B86940
void sub_0000000140B86940(Vector_140B877E0* pDest)
{
    List_140B86940 tList;
    tList.pData = nullptr;
    tList.nSize = 0;
    tList.nCapacity = 0;
    tList.bFixed = 0;
    sub_0000000140B94440(reinterpret_cast<char*>(sub_0000000140B8B7B0()) + 0x5089B0, &tList);

    const auto nCount = tList.nSize;
    if (pDest->nCapacity - pDest->nSize < nCount)
        pDest->Reserve(pDest->nSize + nCount);

    auto pFirst = tList.pData;
    auto pEnd = pFirst + nCount;
    for (Source_140B86940* p = pFirst; p != pEnd; ++p)
    {

        const bool bHasCount = p->bHasCount;
        OptionalId_140B85BE0 tId(p->tId);
        Entry_140B85BE0 tEntry(p->tName, p->tText, MapType_140B86940(p->nType), p->tName, p->nKey, tId, p->tComment);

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
        sub_00000001405E8800(reinterpret_cast<Object_1405E8800*>(&tEntry));
    }

    sub_000000014063F490(reinterpret_cast<Element_14063F490*>(pFirst), reinterpret_cast<Element_14063F490*>(pEnd));

    if (!tList.bFixed)
    {
        void* pData = pFirst;
        sub_0000000140B3AC60()->Free(pData);
    }
}
