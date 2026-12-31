// iblis: std:c++17
#include "D2Assert.h"
#include <string.h>
typedef unsigned long long Size;
struct IAllocator_415AEB00;
struct AllocatorVtbl
{
    void* slots[4];
    void (*Free)(IAllocator_415AEB00*, void*);
};
struct IAllocator_415AEB00
{
    AllocatorVtbl* pVtbl;
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct D2GameStrc;
struct D2UnitStrc;
struct Unit_140237D90;
bool sub_0000000140237D90(Unit_140237D90* pUnit, unsigned char nSet, unsigned int nKey, unsigned short nFlags, unsigned int nValue);   // 0x0000000140237D90

struct SavedStat
{
    unsigned int nKey;                      // 0x00
    unsigned char nSet;                     // 0x04
    unsigned short nFlags;                  // 0x06
    unsigned int nValue;                    // 0x08
};
struct SavedStats
{
    SavedStat* pData;                       // 0x00
    Size nCount;                            // 0x08
    union
    {
        struct { Size nCapacity : 63; Size bInline : 1; };   // 0x10
        long long nRaw;
    };
    bool IsInline() const { return bInline; }

    SavedStats(SavedStats&& tOther);        // 0x000000014029D9F0
    ~SavedStats()
    {
        if (!bInline)
        {
            SavedStat* pMemory = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
            pAllocator->pVtbl->Free(pAllocator, pMemory);
            pData = nullptr;
        }
    }
    SavedStat* begin() { return pData; }
    SavedStat* end() { return pData + nCount; }
};
struct Array_14035D400;
void sub_000000014035D400(Array_14035D400* pThis, Array_14035D400* pOther);   // 0x000000014035D400
void sub_00000001402C65A0(D2UnitStrc* pUnit, SavedStats* pStats);   // 0x00000001402C65A0

inline void* operator new(size_t, void* p, int) { return p; }

struct OptionalStats
{
    alignas(8) char aValue[sizeof(SavedStats)];   // 0x00
    bool bHasValue;                         // 0x18

    OptionalStats() { bHasValue = false; }
    OptionalStats(OptionalStats&& tOther)
    {
        bHasValue = tOther.bHasValue;
        if (bHasValue)
            new (aValue, 0) SavedStats((SavedStats&&)tOther.Raw());
    }
    ~OptionalStats() { Reset(); }
    bool HasValue() const { return bHasValue; }
    SavedStats& Raw() { return *(SavedStats*)aValue; }
    SavedStats& Get()
    {
        D2_ASSERT(bHasValue);
        return *(SavedStats*)aValue;
    }
    __forceinline void Reset()
    {
        if (bHasValue)
            Raw().~SavedStats();
        bHasValue = false;
    }
    __forceinline void Swap(OptionalStats& tOther)
    {
        if (bHasValue && tOther.bHasValue)
            sub_000000014035D400((Array_14035D400*)&Raw(), (Array_14035D400*)&tOther.Raw());
        else if (bHasValue)
        {
            new (tOther.aValue, 0) SavedStats((SavedStats&&)Raw());
            tOther.bHasValue = true;
            Reset();
        }
        else if (tOther.bHasValue)
        {
            new (aValue, 0) SavedStats((SavedStats&&)tOther.Raw());
            bHasValue = true;
            tOther.Reset();
        }
    }
    __forceinline OptionalStats& operator=(OptionalStats&& tOther)
    {
        OptionalStats((OptionalStats&&)tOther).Swap(*this);
        return *this;
    }
};
// noalias (non-original): the link knew that the reader keeps no address of its cursor or its result.
__declspec(noalias) OptionalStats sub_000000014029CB50(const unsigned char** ppRead, const unsigned char* pEnd);   // 0x000000014029CB50

struct SaveMark
{
    int nValue;                             // 0x00

    SaveMark() : nValue(0) {}
};
struct SaveHeader
{
    unsigned int dwMagic;                   // 0x00
    unsigned int aNumbers[4];               // 0x04
    unsigned char nKind;                    // 0x14
    SaveMark tMark;                         // 0x18
    unsigned char aRest[0x40 - 0x1C];       // 0x1C
};
struct SaveSection
{
    unsigned char* pData;                   // 0x00
    int nSize;                              // 0x08
    int n0C;                                // 0x0C
    int n10;                                // 0x10
};
struct SaveSections
{
    SaveSection* pData;                     // 0x00
    Size nCount;                            // 0x08
};
struct D2ClientStrc
{
    char unk0x000[0x280];
    SaveSections tSections;                 // 0x280
};
__forceinline unsigned char* CLIENTS_GetSectionData(D2ClientStrc* pClient, Size nSection)
{
    D2_ASSERT(pClient);
    if (nSection >= pClient->tSections.nCount)
        return nullptr;
    return pClient->tSections.pData[nSection].pData;
}
__forceinline int CLIENTS_GetSectionSize(D2ClientStrc* pClient, Size nSection)
{
    D2_ASSERT(pClient);
    if (nSection >= pClient->tSections.nCount)
        return 0;
    return pClient->tSections.pData[nSection].nSize;
}
struct OptionalHeader
{
    union
    {
        SaveHeader tValue;                  // 0x00
    };
    bool bHasValue;                         // 0x40

    OptionalHeader() { bHasValue = false; }
    OptionalHeader(const SaveHeader& tHeader)
    {
        bHasValue = true;
        new (&tValue, 0) SaveHeader(tHeader);
    }
    SaveHeader& Get()
    {
        D2_ASSERT(bHasValue);
        return tValue;
    }
};
__forceinline OptionalHeader ReadHeader(D2ClientStrc* const& pClient, Size nSection)
{
    const int nSize = CLIENTS_GetSectionSize(pClient, nSection);
    SaveHeader tHeader;
    tHeader.dwMagic = 0xAA55AA55;
    const unsigned char* pData = CLIENTS_GetSectionData(pClient, nSection);
    if ((Size)nSize < sizeof(SaveHeader) || memcmp(&tHeader, pData, 4))
        return OptionalHeader();
    memcpy(&tHeader, pData, sizeof(SaveHeader));
    return OptionalHeader(tHeader);
}

// Reads the stats that a character's save file keeps in sections of its own, and gives them to the player.
// 0x00000001403582D0
int sub_00000001403582D0(D2GameStrc* pGame, D2ClientStrc* pClient, D2UnitStrc* pPlayer)
{
    bool bFound = false;
    int nSection = 0;
    OptionalStats tStats;
    for (;;)
    {
        ++nSection;
        OptionalHeader tHeader = ReadHeader(pClient, nSection);
        if (!tHeader.bHasValue)
            break;
        if (tHeader.Get().nKind != 2)
            continue;
        if (bFound)
            return 30;
        const unsigned char* pRead = CLIENTS_GetSectionData(pClient, nSection) + 0x40;
        const Size nSize = (Size)CLIENTS_GetSectionSize(pClient, nSection) - 0x40;
        tStats = sub_000000014029CB50(&pRead, pRead + nSize);
        if (!tStats.bHasValue)
            return 30;
        for (SavedStat *p = tStats.Get().begin(), *pEnd = tStats.Get().end(); p != pEnd; ++p)
            if (!sub_0000000140237D90((Unit_140237D90*)pPlayer, p->nSet, p->nKey, p->nFlags, p->nValue))
                return 30;
        bFound = true;
    }
    if (tStats.bHasValue)
        sub_00000001402C65A0(pPlayer, &tStats.Get());
    return 0;
}
