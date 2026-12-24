// The callback that turns one poison stat group into a poison entry (stat id, rolled damage scaled by a 1/128 factor,
// duration split by the poison count unless the unit's own duration stat overrides it) and appends it to a list.
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// The allocator's Alloc slot, read into a register before the call as the original does.
typedef void* (*AllocFn)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlignment);

struct StatList;
struct StatRecord;
struct Entry_14020B870
{
    int nKey;                               // 0x00
    int nValue;                             // 0x04
};
struct Table_14020B870
{
    Entry_14020B870* pEntries;              // 0x00
    unsigned long long nCount;              // 0x08
};
struct SeedOwner_0000000140347B50;
struct D2UnitStrc
{
    char unk0x000[0x88];
    StatList* stats;                        // 0x088
    char unk0x090[0x12D];
    unsigned char nDataSet;                 // 0x1BD
};

StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nStatId);   // 0x00000001400DD5D0
int sub_000000014020BB70(StatList* pStatList, int nLayerStat, StatRecord* pRecord);   // 0x000000014020BB70
Entry_14020B870* sub_000000014020B870(Table_14020B870* table, int key);   // 0x000000014020B870
int sub_0000000140347B50(SeedOwner_0000000140347B50* pOwner, int nMin, int nMax, int nMinPercent, int nMaxPercent, int nBonus);   // 0x0000000140347B50

inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatList* pStatList = pUnit->stats;
    if (!pStatList)
        return 0;
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->nDataSet, nStatId);
    if (!pRecord)
        return 0;
    return sub_000000014020BB70(pStatList, (nStatId << 16) | nLayer, pRecord);
}

inline int GetGroupStatValue(Table_14020B870* pTable, int nStatId)
{
    Entry_14020B870* pEntry = sub_000000014020B870(pTable, nStatId << 16);
    int nValue = -1;
    if (pEntry)
        nValue = pEntry->nValue;
    return nValue;
}

struct PoisonEntry
{
    int nStatId;                            // 0x00
    int nDamage;                            // 0x04
    int nDuration;                          // 0x08
};

// A growable array whose capacity word keeps a "storage not owned" flag in its top bit.
struct PoisonArray
{
    PoisonEntry* pData;                     // 0x00
    unsigned long long nSize;               // 0x08
    union
    {
        long long nRaw;                     // 0x10
        struct
        {
            unsigned long long nCapacity : 63;
            unsigned long long bNotOwned : 1;
        };
    };

    void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nNew = (nCapacity >> 1) + nCapacity;
            if (nNew < nRequired)
                nNew = nRequired;
            nCapacity = nNew;
            IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
            AllocFn pfnAlloc = (*reinterpret_cast<AllocFn**>(pAllocator))[1];
            PoisonEntry* pNewData = (PoisonEntry*)pfnAlloc(pAllocator, nNew * sizeof(PoisonEntry), 16);
            PoisonEntry* pOut = pNewData;
            for (PoisonEntry* pOld = pData, *pEnd = pOld + nSize; pOld != pEnd; ++pOut, ++pOld)
                new (pOut) PoisonEntry(*pOld);
            if (nRaw >= 0)
            {
                PoisonEntry* pOldData = pData;
                // non-original: an empty loop that leaves no code; it settles the order of the stores before the free.
                for (int nOnce = 1; nOnce; --nOnce) {}
                IAllocator_415AEB00* pFree = sub_0000000140B3AC60();
                pFree->Free(pOldData);
            }
            pData = pNewData;
            bNotOwned = 0;
        }
    }

    void PushBack(const PoisonEntry& tItem)
    {
        long long nIndex = &tItem - pData;
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        PoisonEntry* pNew = pData + nSize;
        if ((unsigned long long)nIndex < nSize)
            new (pNew) PoisonEntry(pData[nIndex]);
        else
            new (pNew) PoisonEntry(tItem);
        ++nSize;
    }
};

struct PoisonOwner
{
    char unk0x00[0x40];
    PoisonArray tPoisons;                   // 0x40
};

struct PoisonGroup
{
    int nStatId;                            // 0x00
    char unk0x04[4];
    Table_14020B870 tStats;                 // 0x08
};

struct PoisonCallback
{
    PoisonOwner** ppOwner;                  // 0x00
    D2UnitStrc** ppUnit;                    // 0x08
    unsigned char* pFactor;                 // 0x10

    void operator()(PoisonGroup* pGroup) const;
};

// 0x0000000140352A20
void PoisonCallback::operator()(PoisonGroup* pGroup) const
{
    PoisonOwner* pOwner = *ppOwner;
    PoisonEntry tEntry;
    tEntry.nStatId = pGroup->nStatId;
    const unsigned char nFactor = *pFactor;

    const int nPercent = STATLIST_UnitGetStatValue(*ppUnit, 332, 0);
    const int nMax = GetGroupStatValue(&pGroup->tStats, 58);
    const int nMin = GetGroupStatValue(&pGroup->tStats, 57);
    const int nBonusPercent = nMax > 0 ? nPercent : 0;
    D2UnitStrc* pUnit = *ppUnit;
    tEntry.nDamage = sub_0000000140347B50((SeedOwner_0000000140347B50*)pUnit, nMin, nMax, nBonusPercent, nBonusPercent, 0) * nFactor / 128;

    const int nCount = GetGroupStatValue(&pGroup->tStats, 326);
    const int nDurationStat = STATLIST_UnitGetStatValue(*ppUnit, 101, 0);
    int nDuration = nDurationStat;
    const int nLength = GetGroupStatValue(&pGroup->tStats, 59);
    if (nDuration <= 0)
    {
        nDuration = nLength;
        if (nCount > 1)
            nDuration = nLength / nCount;
    }
    tEntry.nDuration = nDuration;

    pOwner->tPoisons.PushBack(tEntry);
}
