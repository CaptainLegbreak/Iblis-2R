// Lowers a defender's resistance by the attacker's negative per-state stats (pierce), past the 95 cap only as far as the
// defender's max-resist bonus allows; states flagged in the states table count five times while under 100.
#include <stdint.h>

struct StatRecord;
struct StatList;
struct Record_140180910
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
    char unk0x0C[8];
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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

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
        
        if ((nCapacity & 0x8000000000000000ULL) == 0)
            sub_0000000140B3AC60()->Free(pMemory);
    }
};

int sub_000000014020E750(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x000000014020E750
StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nStatId);   // 0x00000001400DD5D0
int sub_000000014020BB00(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB00
struct Unit;
struct Output;
void sub_000000014020ED50(Unit* pUnit, int nStatId, Output* pOutput);   // 0x000000014020ED50
Record_140180910* sub_0000000140180910(unsigned char nVersion, int nIndex);   // 0x0000000140180910

inline int STATLIST_UnitGetBaseStatValue(D2UnitStrc* pUnit, int nStatId)
{
    // non-original, no code: an empty loop, which settles the registers around the inlined stat read
    for (int nOnce = 1; nOnce; --nOnce) {}
    if (!pUnit)
        return 0;
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->nDataSet, nStatId);
    if (!pRecord)
        return 0;
    if (!pUnit->stats)
        return 0;
    return sub_000000014020BB00(pUnit->stats, nStatId << 16, pRecord);
}

// 0x000000014034AFA0
int sub_000000014034AFA0(ResistContext* pContext, ResistInfo* pInfo, int nResist)
{
    if (pInfo->nMaxResistStat == -1 || !pContext->bApplyPierce)
        return nResist;

    const int nMaxResistBonus = sub_000000014020E750(pContext->pDefender, pInfo->nMaxResistStat, 0);
    if (!nMaxResistBonus)
        return nResist;

    const int nBaseValue = STATLIST_UnitGetBaseStatValue(pContext->pAttacker, pInfo->nPierceStat);
    
    const unsigned char nVersion = pContext->pGame->nItemsTxtVersion;

    StatePairVector tStates;
    sub_000000014020ED50(reinterpret_cast<Unit*>(pContext->pAttacker), pInfo->nPierceStat, reinterpret_cast<Output*>(&tStates));

    int nTotal = 0;
    int nFlagged = 0;
    int nOther = 0;
    for (StatePair& tPair : tStates)
    {
        StatePair* pPair = &tPair;
        int nValue = pPair->nValue;
        if (nValue < 0)
        {
            nValue = -nValue;
            nTotal += nValue;
            Record_140180910* pRecord;
            if (pPair->nState && nBaseValue >= 100 && (pRecord = sub_0000000140180910(nVersion, pPair->nState)) != nullptr && (pRecord->nFlags15 & 2))
                nFlagged += nValue;
            else
                nOther += nValue;
        }
    }

    if (nTotal + nResist > 95)
    {
        nTotal -= nMaxResistBonus;
        nResist = nTotal + nResist > 95 ? nTotal + nResist : 95;
        nResist -= (100 > nResist ? 5 : 1) * nFlagged;
        // non-original, no code: an empty loop, which keeps the two subtractions apart
        for (int nOnce = 1; nOnce; --nOnce) {}
        nResist -= nOther;
    }

    return nResist;
}
