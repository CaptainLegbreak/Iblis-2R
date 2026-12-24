#include "D2Assert.h"

struct D2UnitStrc;
struct D2GameStrc
{
    char p00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char p107[0x2129];
    D2UnitStrc* pPlayerList[128];          // 0x2230
    D2UnitStrc* pMonsterList[128];         // 0x2630
    D2UnitStrc* pObjectList[128];          // 0x2A30
    D2UnitStrc* pItemList[128];            // 0x2E30
    D2UnitStrc* pMissileList[128];         // 0x3230
};
struct D2ClientStrc { int nId; };
struct D2PlayerDataStrc
{
    char p00[0xF0];
    D2ClientStrc* pClient;                  // 0xF0
};
struct StringRange_14035EB80 { const char* pBegin; const char* pEnd; };
struct IEventSink_14035EB80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int, StringRange_14035EB80*);
};
extern char g_0000000141A04A30[];   // 0x0000000141A04A30
void sub_000000014035FA10(D2ClientStrc* pClient);   // 0x000000014035FA10
struct D2ItemsTxt
{
    char p00[0x134];
    short nTransmogrify;                    // 0x134
};
struct QuestEvent
{
    char p00[8];
    unsigned int nUnitId;                   // 0x08
    char p0C[4];
    D2GameStrc* pGame;                      // 0x10
    unsigned int nValue18;                  // 0x18
};
#pragma pack(push, 1)
struct QuestPacket
{
    unsigned char nHeader;
    unsigned char nType;
    unsigned char nUnk2;
    unsigned char nUnk3;
    unsigned short nValue;
};
#pragma pack(pop)
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    unsigned int id;                        // 0x008
    char p0C[0x4];
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char p18[0x140];
    D2UnitStrc* pListNext;                  // 0x158
};
int sub_000000014032D690(D2UnitStrc* pUnit, int nLevelId);   // 0x000000014032D690
D2UnitStrc* sub_0000000140369690(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int dwCode, int nLevel, int nQuality, int nFlag);   // 0x0000000140369690
D2ItemsTxt* sub_000000014025BCE0(unsigned char nVersion, int nIndex);   // 0x000000014025BCE0
static __declspec(noinline) D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID);

// The verified bucket lookup, kept here so the compiler sees which registers it leaves alone, as the original's
// whole-program build did.
// 0x0000000140377260
static D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
{
    switch (nUnitType)
    {
    case 0:
        return &pGame->pPlayerList[nUnitGUID & 0x7F];
    case 1:
        return &pGame->pMonsterList[nUnitGUID & 0x7F];
    case 2:
        return &pGame->pObjectList[nUnitGUID & 0x7F];
    case 3:
        return &pGame->pMissileList[nUnitGUID & 0x7F];
    case 4:
        return &pGame->pItemList[nUnitGUID & 0x7F];
    }
    return nullptr;
}

inline D2UnitStrc* FindUnit(D2GameStrc* pGame, int nUnitType, unsigned int nUnitId)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppList = sub_0000000140377260(nUnitType, pGame, nUnitId);
    if (!ppList)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppList; pUnit; pUnit = pUnit->pListNext)
        if (pUnit->id == nUnitId)
            return pUnit;
    return nullptr;
}

inline D2ClientStrc* GetClient(D2UnitStrc* pPlayer)
{
    if (pPlayer && pPlayer->dwUnitType == 0) return pPlayer->pPlayerData->pClient; return nullptr;
}

inline void SendPacket(D2UnitStrc* pPlayer, short nValue)
{
    QuestPacket tPacket = {0x5D, 0x21, 0x10, 0, 0};
    tPacket.nValue = nValue;
    D2ClientStrc* pClient = GetClient(pPlayer);
    if (pClient)
    {
        sub_000000014035FA10(pClient);
        StringRange_14035EB80 tRange = {reinterpret_cast<const char*>(&tPacket), reinterpret_cast<const char*>(&tPacket) + sizeof(tPacket)};
        reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(pClient->nId, &tRange);
    }
}

// 0x00000001403917E0
void sub_00000001403917E0(QuestEvent* pEvent)
{
    D2UnitStrc* pPlayer = FindUnit(pEvent->pGame, 0, pEvent->nUnitId);
    if (!pPlayer)
        return;
    D2UnitStrc* pItem = sub_0000000140369690(pEvent->pGame, pPlayer, pEvent->nValue18, sub_000000014032D690(pPlayer, 0), 6, 1);
    if (!pItem)
        return;
    D2ItemsTxt* pRecord = sub_000000014025BCE0(pEvent->pGame->nItemsTxtVersion, pItem->dwClassId);
    SendPacket(pPlayer, pRecord && pRecord->nTransmogrify > 0 ? pRecord->nTransmogrify : 0);
}
