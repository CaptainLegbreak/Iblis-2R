from atom import w,W
import itertools
# 1400E0F10 : player header packet
v='1400E0F10'
H=open('/home/claude/iblis-2r/queue/matched/1400E0E30/candidate.cpp').read()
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
'''+hs+'''extern int g_PlayerIndex;   // 0x0000000141DD2314

void sub_00000001400E0E30(const void* pData, Header_1400E0E30* pHeader);   // 0x00000001400E0E30
Unit* sub_000000014006B290(int nId);   // 0x000000014006B290
void sub_000000014020E5D0(Unit* p, int stat, int value, unsigned short layer);   // 0x000000014020E5D0
void sub_00000001400B2F80(void* pObject, int nFirst, int nSecond, int nThird, int nFourth, int nFifth);   // 0x00000001400B2F80
int sub_000000014006C1A0(D2UnitStrc* pUnit, int nMode);   // 0x000000014006C1A0
void sub_00000001400CB3B0(D2UnitStrc* pUnit, int nMode);   // 0x00000001400CB3B0
void sub_00000001400B6300(D2UnitStrc* pUnit, int nMode);   // 0x00000001400B6300
void sub_000000014011DF10(D2UnitStrc* pUnit, int nValue, int nExtra);   // 0x000000014011DF10
void sub_000000014006C770(D2UnitStrc* pUnit);   // 0x000000014006C770
void sub_00000001400DC810(D2UnitStrc* pUnit, unsigned int nValue);   // 0x00000001400DC810

DELTA
// Reads the packet with the player's life, mana, stamina and place, and applies it to the player.
// 0x00000001400E0F10
void sub_00000001400E0F10(const void* pData)
{
    Header_1400E0E30 tHeader;
    sub_00000001400E0E30(pData, &tHeader);
    D2UnitStrc* pPlayer = (D2UnitStrc*)sub_000000014006B290(g_PlayerIndex);
    if (!pPlayer)
        return;
    int nLife = tHeader.nA << 8;
    sub_000000014020E5D0((Unit*)pPlayer, 6, nLife, 0);
    sub_000000014020E5D0((Unit*)pPlayer, 8, tHeader.nB << 8, 0);
    sub_000000014020E5D0((Unit*)pPlayer, 10, tHeader.nC << 8, 0);
    sub_00000001400B2F80(pPlayer, FIRST, 0, XX, YY);
    if (nLife == 0 && pPlayer->dwAnimMode == 17)
    {
        pPlayer->dwFlagEx &= ~0x40;
        if (sub_000000014006C1A0(pPlayer, 5))
        {
            sub_00000001400CB3B0(pPlayer, 5);
            sub_00000001400B6300(pPlayer, 5);
            sub_000000014011DF10(pPlayer, 5, 0);
        }
        sub_000000014006C770(pPlayer);
    }
    sub_00000001400DC810(pPlayer, tHeader.nH + 0x28);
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
# 140379D00 / 140379BA0
C=AS+'''struct D2BucketNode;
struct D2BucketTable { unsigned long long nBucketCount; D2BucketNode** pBuckets; };
void Member_14006EFD0(D2BucketTable* pTable);   // 0x0000000140077120
struct BucketTable_VV : D2BucketTable
{
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    BucketTable_VV() { nBucketCount = 8; nSize = 0; pBuckets = nullptr; fMaxLoadFactor = 1.0f; }
    ~BucketTable_VV() { Member_14006EFD0(this); }
};
struct Bits_140281330;
struct Quest;
struct Game { char pad[0x104]; unsigned char difficulty; unsigned char field105; unsigned char version; };
struct Record_140214DE0
{
    char pad00[0xA4];
    unsigned int nFormula;                  // 0xA4
};
struct Object_1401B5340;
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
Record_140214DE0* sub_0000000140214DE0(unsigned char nVersion, unsigned int nIndex);   // 0x0000000140214DE0
int sub_000000014028D990(unsigned char version, Object_1401B5340* owner, void* stats, unsigned offset);   // 0x000000014028D990
bool sub_00000001402EE7A0(Game* game);   // 0x00000001402EE7A0
void sub_0000000140379890(Game* pGame, BucketTable_VV* pFirst, BucketTable_VV* pSecond);   // 0x0000000140379890
'''
v='140379D00'
S=C.replace('VV',v)+'''struct Entry_14027A880;
Entry_14027A880* sub_000000014027A880(int nLevel, void* pSeed, BucketTable_140379D00* pFirst, BucketTable_140379D00* pSecond);   // 0x000000014027A880
void sub_00000001402EE8B0(Game* pGame, Entry_14027A880* pEntry, unsigned char nKind);   // 0x00000001402EE8B0
void sub_00000001402F48E0(Game* pGame);   // 0x00000001402F48E0

// Picks an entry for the level that the item's formula gives and starts it for the game; false when there is none.
// 0x0000000140379D00
bool sub_0000000140379D00(Game* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem)
{
    Record_140214DE0* pRecord = sub_0000000140214DE0(pGame->version, pItem ? pItem->dwClassId : -1);
    if (!pRecord)
        return false;
    int nLevel = sub_000000014028D990(pGame->version, (Object_1401B5340*)pUnit, pItem, pRecord->nFormula);
    if (!nLevel || !sub_00000001402EE7A0(pGame))
        return false;
    BucketTable_140379D00 tFirst;
    BucketTable_140379D00 tSecond;
    sub_0000000140379890(pGame, &tFirst, &tSecond);
    D2_ASSERT(pUnit);
    Entry_14027A880* pEntry = sub_000000014027A880(nLevel, pUnit->a28, &tFirst, &tSecond);
    if (!pEntry)
        return false;
    sub_00000001402EE8B0(pGame, pEntry, 2);
    sub_00000001402F48E0(pGame);
    return true;
}
'''
w(v,'a0',S)
v='140379BA0'
S=C.replace('VV',v)+'''bool sub_000000014027AB90(int nLevel, BucketTable_140379BA0* pFirst, BucketTable_140379BA0* pSecond);   // 0x000000014027AB90
void sub_0000000140262540(D2UnitStrc* pUnit);   // 0x0000000140262540

// Whether the item can still give an entry for the level of its formula; tells the unit when it can't.
// 0x0000000140379BA0
bool sub_0000000140379BA0(Game* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem)
{
    if (sub_00000001402EE7A0(pGame))
    {
        Record_140214DE0* pRecord = sub_0000000140214DE0(pGame->version, pItem ? pItem->dwClassId : -1);
        if (pRecord)
        {
            int nLevel = sub_000000014028D990(pGame->version, (Object_1401B5340*)pUnit, pItem, pRecord->nFormula);
            BucketTable_140379BA0 tFirst;
            BucketTable_140379BA0 tSecond;
            sub_0000000140379890(pGame, &tFirst, &tSecond);
            if (sub_000000014027AB90(nLevel, &tFirst, &tSecond))
                return true;
        }
    }
    D2_ASSERT(pUnit);
    pUnit->wB2 = 0x14;
    pUnit->pB8 = pUnit;
    sub_0000000140262540(pUnit);
    pUnit->dwFlagEx |= 0x400;
    return false;
}
'''
w(v,'a0',S); w(v,'a1',S.replace("    pUnit->wB2 = 0x14;\n    pUnit->pB8 = pUnit;","    pUnit->pB8 = pUnit;\n    pUnit->wB2 = 0x14;"))
# 14028CDA0
v='14028CDA0'
S=AS+'''struct SkillRecord
{
    short nSkillId;                         // 0x00
};
struct Entry_14024AAB0
{
    SkillRecord* pRecord;                   // 0x00
    Entry_14024AAB0* pNext;                 // 0x08
    char pad10[0x28];
    int nLevel;                             // 0x38
    char pad3C[0x8];
    int nIndex;                             // 0x44
    char pad48[0x4];
    int n4C;                                // 0x4C
};
struct SkillList { Entry_14024AAB0* pFirst; };
struct Game_14024AAB0
{
    char pad00[0x100];
    SkillList* pSkills;                     // 0x100
    char pad108[0xB5];
    unsigned char nVersion;                 // 0x1BD
};
struct Context_14028CDA0
{
    char pad00[0x28];
    Game_14024AAB0* pUnit;                  // 0x28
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
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0
inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
int sub_000000014024B130(Game_14024AAB0* pGame, Entry_14024AAB0* pEntry, int nFlags);   // 0x000000014024B130
int sub_0000000140246CA0(unsigned char nVersion, Game_14024AAB0* pUnit, unsigned char nFlag, int nSkillId, int nLevel);   // 0x0000000140246CA0
// iblis: differs this caller passes the version in cl and the unit in rdx

// The unit's own copy of a skill: the one that came from no item, else the one of the highest level.
inline Entry_14024AAB0* FindSkill_14028CDA0(Game_14024AAB0* pUnit, int nSkillId)
{
    if (!pUnit || !pUnit->pSkills)
        return nullptr;
    Entry_14024AAB0* pBest = nullptr;
    for (Entry_14024AAB0* pSkill = pUnit->pSkills->pFirst; pSkill; pSkill = pSkill->pNext)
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
inline int GetLevel_14028CDA0(Game_14024AAB0* pUnit, Entry_14024AAB0* pSkill)
{
    if (!pSkill)
        return 0;
    int nLevel = pSkill->nLevel;
    if (pSkill->nIndex == -1)
        nLevel += sub_000000014024B130(pUnit, pSkill, 0);
    if (nLevel < 0)
        nLevel = 0;
    int nMax = *DATATBLS_GetDataTables(pUnit->nVersion)->pMaxLevel;
    return nLevel < nMax ? nLevel : nMax;
}

// A skill formula's value at the level the unit has the skill at.
// 0x000000014028CDA0
int sub_000000014028CDA0(unsigned char nVersion, int nSkillId, int nFlag, void* pUnused, Context_14028CDA0* pContext)
{
    if (!pContext)
        return 0;
    int nLevel = GetLevel_14028CDA0(pContext->pUnit, FindSkill_14028CDA0(pContext->pUnit, nSkillId));
    return sub_0000000140246CA0(nVersion, pContext->pUnit, (unsigned char)nFlag, nSkillId, nLevel);
}
'''
w(v,'a0',S)
# 1402E0780
v='1402E0780'
S=AS+'''struct ItemData_1402E0780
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
    ItemData_1402E0780* pItemData;          // 0x10
};
struct Spec_1402E0780
{
    char pad00[0x40];
    int nQuality;                           // 0x40
};
void sub_00000001402E04B0(Unit** ppItem);   // 0x00000001402E04B0
void sub_00000001402E00C0(Unit* pItem, Spec_1402E0780* pSpec);   // 0x00000001402E00C0
unsigned short sub_000000014022EFB0(Unit* item);   // 0x000000014022EFB0
void sub_0000000140381B10(Unit* pItem, Spec_1402E0780* pSpec);   // 0x0000000140381B10

inline ItemData_1402E0780* GetItemData(Unit* pItem) { return pItem && pItem->dwType == 4 ? pItem->pItemData : nullptr; }
inline int* GetSeed(Unit* pItem)
{
    ItemData_1402E0780* pData = GetItemData(pItem);
    return pData ? &pData->nFirst : nullptr;
}
inline void SetQuality(Unit* pItem, int nQuality)
{
    ItemData_1402E0780* pData = GetItemData(pItem);
    if (pData)
        pData->nQuality = nQuality;
}

// Rolls the item again from the seed it is given and hands back the seed that is left.
// 0x00000001402E0780
void sub_00000001402E0780(void* pUnused, Spec_1402E0780* pSpec, Unit** ppItem, int* pSeed)
{
    sub_00000001402E04B0(ppItem);
    int nSeed = *pSeed;
    Unit* pItem = *ppItem;
    D2_ASSERT(pItem);
    D2_ASSERT(pItem->dwType == 4);
    D2_ASSERT(pItem->pItemData);
    pItem->pItemData->nFileIndex = nSeed;
    int* pItemSeed = GetSeed(*ppItem);
    pItemSeed[0] = nSeed;
    pItemSeed[1] = 666;
    sub_00000001402E00C0(*ppItem, pSpec);
    SetQuality(*ppItem, 3);
    pSpec->nQuality = 3;
    pItem = *ppItem;
    *pSeed = *GetSeed(pItem);
    sub_000000014022EFB0(pItem);
    sub_0000000140381B10(pItem, pSpec);
}
'''
w(v,'a0',S)
