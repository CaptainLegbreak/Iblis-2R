extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
#include "D2Assert.h"
typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

struct StringRange_140313930
{
    const char* pBegin;
    const char* pEnd;
};
struct IEventSink_140313930
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_140313930* pName);
};
extern char g_0000000141915830[];   // 0x0000000141915830
struct Target_140313930 { int nId; };
void sub_00000001403147B0(Target_140313930* pTarget);   // 0x00000001403147B0

struct D2PlayerDataStrc_140346560
{
    char unk0x00[0xF0];
    Target_140313930* pClient;              // 0xF0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    unsigned int dwUnitId;                  // 0x08
    char unk0x0C[0x10 - 0x0C];
    D2PlayerDataStrc_140346560* pPlayerData;    // 0x10
    char unk0x18[0x158 - 0x18];
    D2UnitStrc* pListNext;                  // 0x158
};
struct D2GameStrc
{
    char unk0x000[0x106];
    unsigned char nVersion;                 // 0x106
    char unk0x107[0x2230 - 0x107];
    D2UnitStrc* pPlayerList[128];       // 0x2230
    D2UnitStrc* pMonsterList[128];      // 0x2630
    D2UnitStrc* pObjectList[128];       // 0x2A30
    D2UnitStrc* pItemList[128];         // 0x2E30
    D2UnitStrc* pMissileList[128];      // 0x3230
};
// The verified body of the unit hash lookup, defined here so the caller sees which registers it leaves alone (the
// original keeps the GUID in r8 across the call).
__declspec(noinline)
static D2UnitStrc** sub_000000014032BC10(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID);   // 0x000000014032BC10
__declspec(noinline)
// 0x000000014032BC10
static D2UnitStrc** sub_000000014032BC10(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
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
struct Unit;
int sub_00000001402E43E0(Unit* u, int levelId);   // 0x00000001402E43E0
D2UnitStrc* sub_000000014031E2A0(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nCode, int nItemLevel, int nUnknown, int nCount);   // 0x000000014031E2A0

struct Record_140214DE0
{
    char unk0x000[0x134];
    short wDropSound;                       // 0x134
};
Record_140214DE0* sub_0000000140214DE0(uint8_t nVersion, uint32_t nIndex);   // 0x0000000140214DE0

#pragma pack(push, 1)
struct D2GSPacketSrv5D_140346560
{
    unsigned char nHeader;                  // 0x00
    unsigned char nQuestId;                 // 0x01
    unsigned char nFlags;                   // 0x02
    unsigned char nUnused;                  // 0x03
    short nParam;                           // 0x04
    short nPad;                             // 0x06, not sent
};
#pragma pack(pop)

struct RewardTask_140346560
{
    char unk0x00[0x08];
    unsigned int nPlayerGUID;               // 0x08
    char unk0x0C[0x10 - 0x0C];
    D2GameStrc* pGame;                      // 0x10
    int nItemCode;                          // 0x18
};

// Act 5 quest 3 (Anya) reward: finds the player by GUID, creates the reward item for them and tells their client
// with packet 0x5D (quest 33, flags 0x10) carrying the item's drop sound.
// 0x0000000140346560
void sub_0000000140346560(RewardTask_140346560* pTask, D2GSPacketSrv5D_140346560 tPacket)
{
    unsigned int nPlayerGUID = pTask->nPlayerGUID;
    D2_ASSERT(pTask->pGame);
    D2UnitStrc** ppList = sub_000000014032BC10(0, pTask->pGame, nPlayerGUID);
    if (!ppList)
        return;
    D2UnitStrc* pPlayer = *ppList;
    while (pPlayer && pPlayer->dwUnitId != nPlayerGUID)
        pPlayer = pPlayer->pListNext;
    if (!pPlayer)
        return;
    D2UnitStrc* pItem = sub_000000014031E2A0(pTask->pGame, pPlayer, pTask->nItemCode, sub_00000001402E43E0((Unit*)pPlayer, 0), 6, 1);
    if (!pItem)
        return;
    memset(&tPacket, 0, 6);
    tPacket.nHeader = 0x5D;
    tPacket.nQuestId = 0x21;
    tPacket.nFlags = 0x10;
    short nSound = 0;
    Record_140214DE0* pRecord = sub_0000000140214DE0(pTask->pGame->nVersion, pItem->dwClassId);
    if (pRecord && pRecord->wDropSound > 0)
        nSound = pRecord->wDropSound;
    if (pPlayer->dwUnitType == 0)
    {
        Target_140313930* pClient = pPlayer->pPlayerData->pClient;
        tPacket.nParam = nSound;
        if (pClient)
        {
            sub_00000001403147B0(pClient);
            StringRange_140313930 tRange = { (const char*)&tPacket, (const char*)&tPacket + 6 };
            reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(pClient->nId, &tRange);
        }
    }
}
