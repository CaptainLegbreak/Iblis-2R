#include "D2Assert.h"

struct D2MercDataStrc
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    int bHired;                             // 0x08
    int bAvailable;                         // 0x0C
};
struct D2NpcRecordStrc
{
    unsigned short nNPC;                    // 0x00
    char unk0x02[0x16];
    D2MercDataStrc* pMercData;              // 0x18
    unsigned long long nMercData;           // 0x20
    char unk0x28[0x50];
};
struct D2GameStrc
{
    char unk0x00[0x104];
    unsigned char nSlot;                    // 0x104
    char unk0x105;
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x3731];
    D2NpcRecordStrc* pNpcRecords;           // 0x3838
    unsigned long long nNpcRecords;         // 0x3840
};
struct D2ClientStrc
{
    char unk0x00[0x2B8];
    unsigned char nActNo;                   // 0x2E8
};
struct D2PlayerDataStrc
{
    char unk0x00[0xF0];
    D2ClientStrc* pClient;                  // 0xF0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x0
    int dwClassId;                          // 0x4
    int id;                                 // 0x8
    int mode;                               // 0xC
    D2PlayerDataStrc* pPlayerData;          // 0x10
    unsigned char nAct;                     // 0x18
};
struct Record_14026DD20
{
    char unk0x00[8];
    int nClassId;                           // 0x008
    int nAct;                               // 0x00C
    char unk0x10[4];
    unsigned short nSeller;                 // 0x014
    char unk0x16[0x136];
    unsigned short nFirstName;              // 0x14C
    unsigned short nNameLast;               // 0x14E
};
struct Record_14026DDF0
{
    char unk0x00[0xC];
    int nAct;                               // 0x0C
};
struct D2MercNameStrc
{
    unsigned short nName;                   // 0x00
    int nSeed;                              // 0x04
    void* p08;                              // 0x08

    D2MercNameStrc() {}
};
Record_14026DDF0* sub_000000014026DDF0(unsigned char nVersion, int bHigh, unsigned short nLevel);   // 0x000000014026DDF0
Record_14026DD20* sub_000000014026DD20(unsigned char nType, int bAlt, int nId, int nLevel);   // 0x000000014026DD20
Record_14026DD20* DATATBLS_GetNextHirelingTxtRecordFromActAndDifficulty(unsigned char nVersion, int bExpansion, int nAct, int nDifficulty, Record_14026DD20* pPrevious);   // 0x000000014026DFA0
void* sub_000000014032B170(int n1, int n2, int n3, int n4, void* pGame, void* p6, short n7, int n8, int n9, void* p10);   // 0x000000014032B170
void MONSTERAI_AssignHireling(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pMerc, unsigned short nId, D2MercNameStrc* pName, int bDead);   // 0x0000000140352E70

inline int MONSTERS_GetActFromHirelingTxt(unsigned char nVersion, int bExpansion, unsigned short nName)
{
    const Record_14026DDF0* pRecord = sub_000000014026DDF0(nVersion, bExpansion, nName);
    if (pRecord)
        return pRecord->nAct - 1;
    return 0;
}
inline D2ClientStrc* SUNIT_GetClient(const D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 0)
        return nullptr;
    return pUnit->pPlayerData->pClient;
}
struct NpcSpan
{
    D2NpcRecordStrc* p;
    unsigned long long n;
};
inline D2NpcRecordStrc* SUNITPROXY_GetNpcRecordFromClassId(D2GameStrc* pGame, int nNpc)
{
    const NpcSpan tList = { pGame->pNpcRecords, pGame->nNpcRecords };
    for (int i = 0; i < tList.n; ++i)
    {
        if (tList.p[i].nNPC == nNpc)
            return &tList.p[i];
    }
    D2_ASSERT(nNpc);
    return nullptr;
}

// Makes a hireling for the player: the one of a name, or the next of the act; nullptr when it belongs to another act.
// 0x0000000140372BA0
D2UnitStrc* D2GAME_MERCS_Create(D2GameStrc* pGame, D2UnitStrc* pPlayer, unsigned short nName, int nSeed, unsigned short nId, int nBaseMonster, int bDead)
{
    const int nMercAct = MONSTERS_GetActFromHirelingTxt(pGame->nItemsTxtVersion, pGame->nItemsTxtVersion != 1, nName);
    D2_ASSERT(pPlayer);
    int nAct = pPlayer->nAct;
    if (D2ClientStrc* pClient = SUNIT_GetClient(pPlayer))
        nAct = pClient->nActNo;
    if (pGame->nItemsTxtVersion == 1 && (nMercAct < 0 || nAct != nMercAct))
        return nullptr;
    Record_14026DD20* pRecord;
    if (nId != 0xFFFF)
        pRecord = sub_000000014026DD20(pGame->nItemsTxtVersion, pGame->nItemsTxtVersion != 1, nId, 1);
    else
        pRecord = DATATBLS_GetNextHirelingTxtRecordFromActAndDifficulty(pGame->nItemsTxtVersion, pGame->nItemsTxtVersion != 1, nMercAct, pGame->nSlot, nullptr);
    D2_ASSERT(pRecord);
    const unsigned short nSeller = pRecord->nSeller;
    const unsigned short nNameFirst = pRecord->nFirstName;
    int nClassId = nBaseMonster;
    if (!nClassId)
        nClassId = pRecord->nClassId;
    if (nName < nNameFirst || nName > pRecord->nNameLast)
        nName = nNameFirst;
    D2NpcRecordStrc* pNpc = SUNITPROXY_GetNpcRecordFromClassId(pGame, nSeller);
    if (pNpc->nMercData)
    {
        D2MercDataStrc& tMerc = pNpc->pMercData[(unsigned long long)nName - nNameFirst];
        if (!tMerc.bAvailable)
            tMerc.bHired = 1;
    }
    D2UnitStrc* pMerc = static_cast<D2UnitStrc*>(sub_000000014032B170(1, static_cast<short>(nClassId), 0, 0, pGame, nullptr, 1, bDead ? 12 : 1, 0, nullptr));
    if (!pMerc)
        return nullptr;
    D2MercNameStrc tName;
    tName.nSeed = nSeed;
    tName.nName = nName;
    MONSTERAI_AssignHireling(pGame, pPlayer, pMerc, nId, &tName, bDead);
    return pMerc;
}
