#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;

struct D2GameStrc;
struct Client_0000000140390490
{
    int nId;                                // 0x00
};
struct PlayerData_0000000140390490
{
    char unk0x00[0xF0];
    Client_0000000140390490* pClient;                    // 0xF0
};
struct D2UnitStrc
{
    int nUnitType;                          // 0x00
    uint32_t dwClassId;                     // 0x04
    char unk0x08[0x10 - 0x08];
    PlayerData_0000000140390490* pPlayerData;            // 0x10
    char unk0x18[0xB2 - 0x18];
    uint16_t nSoundId;                      // 0xB2
    char unk0xB4[0xB8 - 0xB4];
    D2UnitStrc* pSoundSync;                 // 0xB8
    char unk0xC0[0x124 - 0xC0];
    uint32_t dwFlagEx;                      // 0x124
};
struct D2BitBufferStrc
{
    uint8_t* pBuffer;                       // 0x00
};

struct ByteRange_0000000140390490
{
    const char* pBegin;
    const char* pEnd;
};
struct IEventSink_0000000140390490
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, ByteRange_0000000140390490* pData);
};
extern char g_0000000141A04A30[];   // 0x0000000141A04A30

// Quest-state packet (command 0x5D): 4-byte header and a trailing word, 6 bytes on the wire.
struct QuestHeader_0000000140390490
{
    uint8_t nCommand;
    uint8_t nQuestId;
    uint8_t nState;
    uint8_t nPad;
};
struct QuestPacket_0000000140390490
{
    QuestHeader_0000000140390490 tHeader;
    uint16_t nUnused;
};

struct Owner_14030DF30;
struct Unit_14030DF30;
void* sub_000000014030DF30(Owner_14030DF30* pOwner, Unit_14030DF30* pUnit);   // 0x000000014030DF30
void sub_00000001402AA2B0(D2UnitStrc* pUnit);   // 0x00000001402AA2B0
void sub_000000014035FA10(Client_0000000140390490* pClient);   // 0x000000014035FA10

inline int QuestRecord_GetBit(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] >> (nBit & 7)) & 1;
}

inline void SUNIT_AttachSound(D2UnitStrc* pUnit, int nSound, D2UnitStrc* pSoundUnit)
{
    D2_ASSERT(pUnit);
    pUnit->pSoundSync = pSoundUnit;
    pUnit->nSoundId = nSound;
    sub_00000001402AA2B0(pUnit);
    pUnit->dwFlagEx |= 0x400;
}


inline Client_0000000140390490* UNITS_GetClient(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->nUnitType == 0)
        return pUnit->pPlayerData->pClient;
    return nullptr;
}

inline void D2GAME_SendPacket(Client_0000000140390490* pClient, const void* pData, unsigned long long nSize)
{
    if (!pClient)
        return;
    sub_000000014035FA10(pClient);
    int nId = pClient->nId;
    ByteRange_0000000140390490 tData = { (const char*)pData, (const char*)pData + nSize };
    reinterpret_cast<IEventSink_0000000140390490*>(g_0000000141A04A30)->Send(nId, &tData);
}

inline QuestPacket_0000000140390490 QuestPacket_Make(uint8_t nQuestId, uint8_t nState)
{
    QuestHeader_0000000140390490 tHeader = {};
    tHeader.nCommand = 0x5D;
    tHeader.nQuestId = nQuestId;
    tHeader.nState = nState;
    QuestPacket_0000000140390490 tPacket;
    tPacket.tHeader = tHeader;
    tPacket.nUnused = 0;
    return tPacket;
}

// If state 13 of quest record 40 is set, send quest packet 0x24 (state 2) to the player's client and play sound 0x5a.
// 0x0000000140390490
int sub_0000000140390490(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    D2BitBufferStrc* pQuestFlags = (D2BitBufferStrc*)sub_000000014030DF30((Owner_14030DF30*)pGame, (Unit_14030DF30*)pPlayer);
    D2_ASSERT(pQuestFlags);
    if (QuestRecord_GetBit(pQuestFlags, 40, 13))
    {
        Client_0000000140390490* pClient = UNITS_GetClient(pPlayer);
        QuestPacket_0000000140390490 tPacket = QuestPacket_Make(0x24, 2);
        D2GAME_SendPacket(pClient, &tPacket, sizeof(tPacket));

        SUNIT_AttachSound(pPlayer, 0x5a, pPlayer);
    }
    return 0;
}
