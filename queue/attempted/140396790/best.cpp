// Adds the defender's own per-state resistance (states flagged 4 count a fifth once the attacker's pierce reaches
// 100) and its base resistance stat to a resistance value.
#include <stdint.h>

struct StatRecord;
struct StatList;
struct Record_1401B75D0
{
    char unk0x00[0x15];
    unsigned char nFlags15;                 // 0x15
};
struct D2UnitStrc
{
    char unk0x000[0x88];
    StatList* stats;                   // 0x088
    char unk0x090[0x12D];
    unsigned char nDataSet;                 // 0x1BD
};
struct D2GameStrc
{
    char unk0x000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct ResistContext
{
    D2GameStrc* pGame;                      // 0x00
    char unk0x08[8];
    D2UnitStrc* pDefender;                  // 0x10
    D2UnitStrc* pAttacker;                  // 0x18
    char unk0x20[4];
    int bApplyPierce;                       // 0x24
};
struct ResistInfo
{
    char unk0x00[8];
    int nPierceStat;                        // 0x08
    char unk0x0C[4];
    int nResistStat;                        // 0x10
    int nMaxResistStat;                     // 0x14
};
struct StatePair
{
    int nState;                             // 0x00
    int nValue;                             // 0x04
};

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct StatePairVector
{
    StatePair* pData;                       // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10, top bit: pData is the inline storage
    StatePair aInline[10];                  // 0x18

    StatePairVector()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000A;
    }
    StatePair* begin()
    {
        return pData;
    }
    StatePair* end()
    {
        return pData + nSize;
    }
    ~StatePairVector()
    {
        StatePair* pMemory = pData;
        for (int nOnce = 1; nOnce; --nOnce) {}
        if ((nCapacity & 0x8000000000000000ULL) == 0)
            sub_0000000140BB4BD0()->Free(pMemory);
    }
};

int sub_0000000140254590(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x0000000140254590
StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nStatId);   // 0x00000001400F94C0
int sub_0000000140250EA0(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250EA0
struct Unit;
struct Output;
void sub_0000000140254B90(Unit* pUnit, int nStatId, Output* pOutput);   // 0x0000000140254B90
Record_1401B75D0* sub_00000001401B75D0(unsigned char nVersion, int nIndex);   // 0x00000001401B75D0

inline int STATLIST_UnitGetBaseStatValue(D2UnitStrc* pUnit, int nStatId)
{
    for (int nOnce = 1; nOnce; --nOnce) {}
    if (!pUnit)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->nDataSet, nStatId);
    if (!pRecord)
        return 0;
    if (!pUnit->stats)
        return 0;
    return sub_0000000140250EA0(pUnit->stats, nStatId << 16, pRecord);
}

// 0x0000000140396790
int sub_0000000140396790(ResistContext* pContext, ResistInfo* pInfo, int nResist)
{
    if (pInfo->nResistStat == -1 || (nResist >= 100 && pContext->bApplyPierce))
        return nResist;

    if (!sub_0000000140254590(pContext->pDefender, pInfo->nResistStat, 0))
        return nResist;

    const int nDefenderValue = STATLIST_UnitGetBaseStatValue(pContext->pDefender, pInfo->nResistStat);
    const int nPierceValue = STATLIST_UnitGetBaseStatValue(pContext->pAttacker, pInfo->nPierceStat);
    const unsigned char nVersion = pContext->pGame->nItemsTxtVersion;

    StatePairVector tStates;
    sub_0000000140254B90(reinterpret_cast<Unit*>(pContext->pDefender), pInfo->nResistStat, reinterpret_cast<Output*>(&tStates));

    int nStateResist = 0;
    for (StatePair& tPair : tStates)
    {
        if (tPair.nValue > 0)
        {
            Record_1401B75D0* pRecord;
            if (tPair.nState && nPierceValue >= 100 && (pRecord = sub_00000001401B75D0(nVersion, tPair.nState)) != nullptr && (pRecord->nFlags15 & 4))
                nStateResist += tPair.nValue / 5;
            else
                nStateResist += tPair.nValue;
        }
    }

    return nResist - nStateResist - nDefenderValue;
}
