#include "D2Assert.h"
// Sends a client the 0x71 monster packet: the monster's id and the given fields, then the current page (15 entries
// of 4 bytes) of the monster's entry list, when the page exists and the packet stays within 255 bytes.
struct D2UnitStrc;
struct D2GameStrc
{
    char _unk0x00[0x2230];
    D2UnitStrc* pPlayerList[128];       // 0x2230
    D2UnitStrc* pMonsterList[128];      // 0x2630
    D2UnitStrc* pObjectList[128];       // 0x2A30
    D2UnitStrc* pItemList[128];         // 0x2E30
    D2UnitStrc* pMissileList[128];      // 0x3230
    D2UnitStrc* pSpecialList;         // 0x3630, proved by current caller
};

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

extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct StringRange_140313930 { const char* pBegin; const char* pEnd; };
struct IEventSink_140313930 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4(); virtual void Send(int, StringRange_140313930*); };
extern char g_0000000141915830[]; // 0x0000000141915830
struct Target_140313930 { int nId; };
void sub_00000001403147B0(Target_140313930*); // 0x00000001403147B0

struct D2MonsterData_1403129F0
{
    char pad00[0x34];
    unsigned char nEntryCount;   // 0x34
    char pad35[0xB8 - 0x35];
    int nPage;   // 0xB8
    char padBC[0xC8 - 0xBC];
    unsigned int aEntries[1];   // 0xC8
};

struct D2UnitStrc
{
    int dwUnitType;   // 0x00
    unsigned int dwClassId;   // 0x04
    unsigned int dwUnitId;   // 0x08
    char pad0C[0x38 - 0x0C];
    D2MonsterData_1403129F0* pMonsterData;   // 0x38
    char pad40[0x158 - 0x40];
    D2UnitStrc* pNextBucket;   // 0x158
};

struct D2ClientStrc_1403129F0
{
    int nClientId;   // 0x000
    char pad004[0x2E0 - 4];
    D2GameStrc* pGame;   // 0x2E0
};

#pragma pack(push, 1)
struct Packet_1403129F0
{
    unsigned char nHeader;   // 0x00
    unsigned char nUnitType;   // 0x01
    unsigned int nUnitId;   // 0x02
    int nValue;   // 0x06
    unsigned char nFlag;   // 0x0A
    unsigned short nA;   // 0x0B
    unsigned short nB;   // 0x0D
    unsigned short nC;   // 0x0F
    unsigned short nD;   // 0x11
    unsigned short nE;   // 0x13
    unsigned char nCount;   // 0x15
    unsigned char nPage;   // 0x16
    unsigned int aEntries[15];   // 0x17
};
#pragma pack(pop)

// 0x00000001403129F0
void sub_00000001403129F0(D2ClientStrc_1403129F0* pClient, void* pUnused, unsigned int nUnitId, unsigned short nA,
    unsigned short nB, unsigned short nC, unsigned short nD, int nValue, int nUnused, unsigned char nFlag)
{
    D2_ASSERT(pClient);
    D2GameStrc* pGame = pClient->pGame;
    D2_ASSERT(pGame);

    D2UnitStrc** ppBucket = sub_000000014032BC10(1, pGame, nUnitId);
    if (!ppBucket)
        return;
    D2UnitStrc* pUnit = *ppBucket;
    while (pUnit && pUnit->dwUnitId != nUnitId)
        pUnit = pUnit->pNextBucket;
    if (!pUnit)
        return;
    D2_ASSERT(pUnit->dwUnitType != 5);

    unsigned char nSize = 0x17;
    D2MonsterData_1403129F0* pMonsterData = pUnit->pMonsterData;
    Packet_1403129F0 tPacket;
    tPacket.nHeader = 0x71;
    tPacket.nUnitType = 1;
    tPacket.nUnitId = nUnitId;
    tPacket.nA = nA;
    tPacket.nB = nB;
    tPacket.nC = nC;
    tPacket.nD = nD;
    tPacket.nValue = nValue;
    tPacket.nFlag = nFlag;
    tPacket.nE = 0;
    tPacket.nCount = 0;
    D2_ASSERT(pMonsterData);
    if (pMonsterData->nEntryCount)
    {
        int nPage = pMonsterData->nPage;
        int nLeft = pMonsterData->nEntryCount - nPage * 15;
        if (nLeft >= 0)
        {
            int nCount = nLeft > 15 ? 15 : nLeft;
            int nBytes = nCount * 4;
            if (nCount > 0)
                memcpy(tPacket.aEntries, &pMonsterData->aEntries[nPage * 15], nBytes);
            nBytes += 0x17;
            if (nBytes > 0xFF)
                nSize = 0;
            else
            {
                tPacket.nCount = (unsigned char)nCount;
                nSize = (unsigned char)nBytes;
            }
        }
    }
    tPacket.nPage = (unsigned char)pMonsterData->nPage;
    sub_00000001403147B0((Target_140313930*)pClient);
    StringRange_140313930 tRange = { (const char*)&tPacket, (const char*)&tPacket + nSize };
    reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(pClient->nClientId, &tRange);
}
