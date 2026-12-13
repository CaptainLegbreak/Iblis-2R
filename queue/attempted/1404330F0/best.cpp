#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;

struct D2GameStrc;
struct Client_00000001404330F0
{
    int nId;                                // 0x00
};
struct PlayerData_00000001404330F0
{
    char unk0x00[0xF0];
    Client_00000001404330F0* pClient;                    // 0xF0
};
struct D2UnitStrc
{
    int nUnitType;                          // 0x00
    uint32_t dwClassId;                     // 0x04
    char unk0x08[0x10 - 0x08];
    PlayerData_00000001404330F0* pPlayerData;            // 0x10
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

struct ByteRange_00000001404330F0
{
    const char* pBegin;
    const char* pEnd;
};
struct IEventSink_00000001404330F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, ByteRange_00000001404330F0* pData);
};
extern char g_0000000141A04A30[];   // 0x0000000141A04A30

// Quest-state packet (command 0x5D): 4-byte header and a trailing word, 6 bytes on the wire.
struct QuestHeader_00000001404330F0
{
    uint8_t nCommand;
    uint8_t nQuestId;
    uint8_t nState;
    uint8_t nPad;
};
struct QuestPacket_00000001404330F0
{
    QuestHeader_00000001404330F0 tHeader;
    uint16_t nUnused;
};

struct Owner_14030DF30;
struct Unit_14030DF30;
void* sub_000000014030DF30(Owner_14030DF30* pOwner, Unit_14030DF30* pUnit);   // 0x000000014030DF30
void sub_00000001402AA2B0(D2UnitStrc* pUnit);   // 0x00000001402AA2B0
void sub_000000014035FA10(Client_00000001404330F0* pClient);   // 0x000000014035FA10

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

// If state 13 of quest record 26 is set, send quest packet 0x17 (state 2) to the player's client and play sound 0x52.
// 0x00000001404330F0
int sub_00000001404330F0(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    D2BitBufferStrc* pQuestFlags = (D2BitBufferStrc*)sub_000000014030DF30((Owner_14030DF30*)pGame, (Unit_14030DF30*)pPlayer);
    D2_ASSERT(pQuestFlags);
    if (QuestRecord_GetBit(pQuestFlags, 26, 13))
    {
        Client_00000001404330F0* pClient = (pPlayer && pPlayer->nUnitType == 0) ? pPlayer->pPlayerData->pClient : nullptr;

        QuestHeader_00000001404330F0 tHeader = {};
        tHeader.nCommand = 0x5D;
        tHeader.nQuestId = 0x17;
        tHeader.nState = 2;
        QuestPacket_00000001404330F0 tPacket;
        tPacket.tHeader = tHeader;
        tPacket.nUnused = 0;

        if (pClient)
        {
            sub_000000014035FA10(pClient);
            int nId = pClient->nId;
            ByteRange_00000001404330F0 tData = { (const char*)&tPacket, (const char*)&tPacket + sizeof(tPacket) };
            reinterpret_cast<IEventSink_00000001404330F0*>(g_0000000141A04A30)->Send(nId, &tData);
        }

        SUNIT_AttachSound(pPlayer, 0x52, pPlayer);
    }
    return 0;
}
