from atom import w,W
import itertools
# 1400FD190 : player header packet
v='1400FD190'
H=open('/home/claude/iblis-2r/queue/matched/1400FD0B0/candidate.cpp').read()
hs=H[H.index("#pragma pack(push"):H.index("// Unpacks")]
S='''struct Unit;
struct D2UnitStrc
{
    unsigned int dwType;                    // 0x000
    unsigned int dwClassId;                 // 0x004
    unsigned int dwUnitId;                  // 0x008
    unsigned int dwAnimMode;                // 0x00C
    char pad10[0x114];
    unsigned int dwFlagEx;                  // 0x124
};
'''+hs+'''extern int g_PlayerIndex;   // 0x0000000141EBE5EC

void sub_00000001400FD0B0(const void* pData, Header_1400FD0B0* pHeader);   // 0x00000001400FD0B0
Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
void sub_0000000140254410(Unit* p, int stat, int value, unsigned short layer);   // 0x0000000140254410
void sub_00000001400CA530(void* pObject, int nFirst, int nSecond, int nThird, int nFourth, int nFifth);   // 0x00000001400CA530
int sub_0000000140075CF0(D2UnitStrc* pUnit, int nMode);   // 0x0000000140075CF0
void sub_00000001400E2A20(D2UnitStrc* pUnit, int nMode);   // 0x00000001400E2A20
void sub_00000001400CD890(D2UnitStrc* pUnit, int nMode);   // 0x00000001400CD890
void sub_0000000140143330(D2UnitStrc* pUnit, int nValue, int nExtra);   // 0x0000000140143330
void sub_0000000140076350(D2UnitStrc* pUnit);   // 0x0000000140076350
void sub_00000001400F8700(D2UnitStrc* pUnit, unsigned int nValue);   // 0x00000001400F8700

DELTA
// Reads the packet with the player's life, mana, stamina and place, and applies it to the player.
// 0x00000001400FD190
void sub_00000001400FD190(const void* pData)
{
    Header_1400FD0B0 tHeader;
    sub_00000001400FD0B0(pData, &tHeader);
    D2UnitStrc* pPlayer = (D2UnitStrc*)sub_0000000140073B10(g_PlayerIndex);
    if (!pPlayer)
        return;
    int nLife = tHeader.nA << 8;
    sub_0000000140254410((Unit*)pPlayer, 6, nLife, 0);
    sub_0000000140254410((Unit*)pPlayer, 8, tHeader.nB << 8, 0);
    sub_0000000140254410((Unit*)pPlayer, 10, tHeader.nC << 8, 0);
    sub_00000001400CA530(pPlayer, FIRST, 0, XX, YY);
    if (nLife == 0 && pPlayer->dwAnimMode == 17)
    {
        pPlayer->dwFlagEx &= ~0x40;
        if (sub_0000000140075CF0(pPlayer, 5))
        {
            sub_00000001400E2A20(pPlayer, 5);
            sub_00000001400CD890(pPlayer, 5);
            sub_0000000140143330(pPlayer, 5, 0);
        }
        sub_0000000140076350(pPlayer);
    }
    sub_00000001400F8700(pPlayer, tHeader.nH + 0x28);
}
'''
D=["inline int Delta(int n) { return n > 0x80 ? n - 0x100 : n; }","inline int Delta(unsigned int n) { return n <= 0x80 ? n : n - 0x100; }","inline short Delta(unsigned int n) { return (short)(n <= 0x80 ? n : n - 0x100); }","inline short Delta(int n) { return (short)(n > 0x80 ? n - 0x100 : n); }","inline unsigned short Delta(unsigned char n) { return n <= 0x80 ? n : n - 0x100; }"]
S=S.replace("FIRST, 0, XX, YY","tHeader.nD0, 0")  # placeholder
n=0
for d in D:
    a="(unsigned short)(tHeader.nD + Delta(tHeader.nF))"; b="(unsigned short)(tHeader.nE + Delta(tHeader.nG))"
    w(v,f'a{n}',S.replace("DELTA",d).replace("tHeader.nD0, 0",f"tHeader.nD, tHeader.nE, 0, {a}, {b}")); n+=1
AS='''#include "D2Assert.h"
'''
# 1403C59D0 / 1403C5870
C=AS+'''struct D2BucketNode;
struct D2BucketTable { unsigned long long nBucketCount; D2BucketNode** pBuckets; };
void Member_140079D20(D2BucketTable* pTable);   // 0x0000000140085E30
struct BucketTable_VV : D2BucketTable
{
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    BucketTable_VV() { nBucketCount = 8; nSize = 0; pBuckets = nullptr; fMaxLoadFactor = 1.0f; }
    ~BucketTable_VV() { Member_140079D20(this); }
};
struct Bits_1402CA820;
struct Quest;
struct Game { char pad[0x104]; unsigned char difficulty; unsigned char field105; unsigned char version; };
struct Record_14025BCE0
{
    char pad00[0xA4];
    unsigned int nFormula;                  // 0xA4
};
struct Object_1402019A0;
struct D2UnitStrc
{
    unsigned int dwUnitType;                // 0x000
    unsigned int dwClassId;                 // 0x004
    char pad08[0x20];
    char a28[0x8A];                         // 0x028
    unsigned short wB2;                     // 0x0B2
    char padB4[4];
    D2UnitStrc* pB8;                        // 0x0B8
    char padC0[0x64];
    unsigned int dwFlagEx;                  // 0x124
};
Record_14025BCE0* sub_000000014025BCE0(unsigned char nVersion, unsigned int nIndex);   // 0x000000014025BCE0
int sub_00000001402C1D60(unsigned char version, Object_1402019A0* owner, void* stats, unsigned offset);   // 0x00000001402C1D60
bool sub_0000000140338D90(Game* game);   // 0x0000000140338D90
void sub_00000001403C5560(Game* pGame, BucketTable_VV* pFirst, BucketTable_VV* pSecond);   // 0x00000001403C5560
'''
v='1403C59D0'
S=C.replace('VV',v)+'''struct Entry_1402C3970;
Entry_1402C3970* sub_00000001402C3970(int nLevel, void* pSeed, BucketTable_1403C59D0* pFirst, BucketTable_1403C59D0* pSecond);   // 0x00000001402C3970
void sub_0000000140338EA0(Game* pGame, Entry_1402C3970* pEntry, unsigned char nKind);   // 0x0000000140338EA0
void sub_000000014033F8E0(Game* pGame);   // 0x000000014033F8E0

// Picks an entry for the level that the item's formula gives and starts it for the game; false when there is none.
// 0x00000001403C59D0
bool sub_00000001403C59D0(Game* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem)
{
    Record_14025BCE0* pRecord = sub_000000014025BCE0(pGame->version, pItem ? pItem->dwClassId : -1);
    if (!pRecord)
        return false;
    int nLevel = sub_00000001402C1D60(pGame->version, (Object_1402019A0*)pUnit, pItem, pRecord->nFormula);
    if (!nLevel || !sub_0000000140338D90(pGame))
        return false;
    BucketTable_1403C59D0 tFirst;
    BucketTable_1403C59D0 tSecond;
    sub_00000001403C5560(pGame, &tFirst, &tSecond);
    D2_ASSERT(pUnit);
    Entry_1402C3970* pEntry = sub_00000001402C3970(nLevel, pUnit->a28, &tFirst, &tSecond);
    if (!pEntry)
        return false;
    sub_0000000140338EA0(pGame, pEntry, 2);
    sub_000000014033F8E0(pGame);
    return true;
}
'''
w(v,'a0',S)
v='1403C5870'
S=C.replace('VV',v)+'''bool sub_00000001402C3C80(int nLevel, BucketTable_1403C5870* pFirst, BucketTable_1403C5870* pSecond);   // 0x00000001402C3C80
void sub_00000001402AA2B0(D2UnitStrc* pUnit);   // 0x00000001402AA2B0

// Whether the item can still give an entry for the level of its formula; tells the unit when it can't.
// 0x00000001403C5870
bool sub_00000001403C5870(Game* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem)
{
    if (sub_0000000140338D90(pGame))
    {
        Record_14025BCE0* pRecord = sub_000000014025BCE0(pGame->version, pItem ? pItem->dwClassId : -1);
        if (pRecord)
        {
            int nLevel = sub_00000001402C1D60(pGame->version, (Object_1402019A0*)pUnit, pItem, pRecord->nFormula);
            BucketTable_1403C5870 tFirst;
            BucketTable_1403C5870 tSecond;
            sub_00000001403C5560(pGame, &tFirst, &tSecond);
            if (sub_00000001402C3C80(nLevel, &tFirst, &tSecond))
                return true;
        }
    }
    D2_ASSERT(pUnit);
    pUnit->wB2 = 0x14;
    pUnit->pB8 = pUnit;
    sub_00000001402AA2B0(pUnit);
    pUnit->dwFlagEx |= 0x400;
    return false;
}
'''
w(v,'a0',S); w(v,'a1',S.replace("    pUnit->wB2 = 0x14;\n    pUnit->pB8 = pUnit;","    pUnit->pB8 = pUnit;\n    pUnit->wB2 = 0x14;"))
# 1402C1170
v='1402C1170'
S=AS+'''struct SkillRecord
{
    short nSkillId;                         // 0x00
};
struct Entry_140291B00
{
    SkillRecord* pRecord;                   // 0x00
    Entry_140291B00* pNext;                 // 0x08
    char pad10[0x28];
    int nLevel;                             // 0x38
    char pad3C[0x8];
    int nIndex;                             // 0x44
    char pad48[0x4];
    int n4C;                                // 0x4C
};
struct SkillList { Entry_140291B00* pFirst; };
struct Game_140291B00
{
    char pad00[0x100];
    SkillList* pSkills;                     // 0x100
    char pad108[0xB5];
    unsigned char nVersion;                 // 0x1BD
};
struct Context_1402C1170
{
    char pad00[0x28];
    Game_140291B00* pUnit;                  // 0x28
};
struct D2DataTablesStrc
{
    char pad0000[0x1500];
    int* pMaxLevel;                         // 0x1500
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40
inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
int sub_0000000140292180(Game_140291B00* pGame, Entry_140291B00* pEntry, int nFlags);   // 0x0000000140292180
int sub_000000014028DCD0(unsigned char nVersion, Game_140291B00* pUnit, unsigned char nFlag, int nSkillId, int nLevel);   // 0x000000014028DCD0
// iblis: differs this caller passes the version in cl and the unit in rdx

// The unit's own copy of a skill: the one that came from no item, else the one of the highest level.
inline Entry_140291B00* FindSkill_1402C1170(Game_140291B00* pUnit, int nSkillId)
{
    if (!pUnit || !pUnit->pSkills)
        return nullptr;
    Entry_140291B00* pBest = nullptr;
    for (Entry_140291B00* pSkill = pUnit->pSkills->pFirst; pSkill; pSkill = pSkill->pNext)
    {
        if (pSkill->pRecord->nSkillId != nSkillId || pSkill->n4C != 0)
            continue;
        if (!pBest)
            pBest = pSkill;
        else if (pSkill->nIndex == -1)
            pBest = pSkill;
        else if (pBest->nIndex != -1 && pSkill->nLevel > pBest->nLevel)
            pBest = pSkill;
    }
    return pBest;
}
inline int GetLevel_1402C1170(Game_140291B00* pUnit, Entry_140291B00* pSkill)
{
    if (!pSkill)
        return 0;
    int nLevel = pSkill->nLevel;
    if (pSkill->nIndex == -1)
        nLevel += sub_0000000140292180(pUnit, pSkill, 0);
    if (nLevel < 0)
        nLevel = 0;
    int nMax = *DATATBLS_GetDataTables(pUnit->nVersion)->pMaxLevel;
    return nLevel < nMax ? nLevel : nMax;
}

// A skill formula's value at the level the unit has the skill at.
// 0x00000001402C1170
int sub_00000001402C1170(unsigned char nVersion, int nSkillId, int nFlag, void* pUnused, Context_1402C1170* pContext)
{
    if (!pContext)
        return 0;
    int nLevel = GetLevel_1402C1170(pContext->pUnit, FindSkill_1402C1170(pContext->pUnit, nSkillId));
    return sub_000000014028DCD0(nVersion, pContext->pUnit, (unsigned char)nFlag, nSkillId, nLevel);
}
'''
w(v,'a0',S)
# 140329C40
v='140329C40'
S=AS+'''struct ItemData_140329C40
{
    int nQuality;                           // 0x00
    int nFirst;                             // 0x04
    int n08;                                // 0x08
    char pad0C[4];
    unsigned int nFileIndex;                // 0x10
};
struct Unit
{
    unsigned int dwType;                    // 0x00
    char pad04[0xC];
    ItemData_140329C40* pItemData;          // 0x10
};
struct Spec_140329C40
{
    char pad00[0x40];
    int nQuality;                           // 0x40
};
void sub_0000000140329970(Unit** ppItem);   // 0x0000000140329970
void sub_0000000140329580(Unit* pItem, Spec_140329C40* pSpec);   // 0x0000000140329580
unsigned short sub_0000000140275C80(Unit* item);   // 0x0000000140275C80
void sub_00000001403CD750(Unit* pItem, Spec_140329C40* pSpec);   // 0x00000001403CD750

inline ItemData_140329C40* GetItemData(Unit* pItem) { return pItem && pItem->dwType == 4 ? pItem->pItemData : nullptr; }
inline int* GetSeed(Unit* pItem)
{
    ItemData_140329C40* pData = GetItemData(pItem);
    return pData ? &pData->nFirst : nullptr;
}
inline void SetQuality(Unit* pItem, int nQuality)
{
    ItemData_140329C40* pData = GetItemData(pItem);
    if (pData)
        pData->nQuality = nQuality;
}

// Rolls the item again from the seed it is given and hands back the seed that is left.
// 0x0000000140329C40
void sub_0000000140329C40(void* pUnused, Spec_140329C40* pSpec, Unit** ppItem, int* pSeed)
{
    sub_0000000140329970(ppItem);
    int nSeed = *pSeed;
    Unit* pItem = *ppItem;
    D2_ASSERT(pItem);
    D2_ASSERT(pItem->dwType == 4);
    D2_ASSERT(pItem->pItemData);
    pItem->pItemData->nFileIndex = nSeed;
    int* pItemSeed = GetSeed(*ppItem);
    pItemSeed[0] = nSeed;
    pItemSeed[1] = 666;
    sub_0000000140329580(*ppItem, pSpec);
    SetQuality(*ppItem, 3);
    pSpec->nQuality = 3;
    pItem = *ppItem;
    *pSeed = *GetSeed(pItem);
    sub_0000000140275C80(pItem);
    sub_00000001403CD750(pItem, pSpec);
}
'''
w(v,'a0',S)
