#include "D2Assert.h"
struct Level_140391430 { char pad00[0x51]; unsigned char nFlags51; };
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    int mode;                             // 0x0C
    struct PlayerData_140391430* pPlayerData;   // 0x10
    char pad18[0xB2 - 0x18];
    unsigned short nSoundId;           // 0xB2
    int padB4;
    D2UnitStrc* pSoundSync;                  // 0xB8
    char padC0[0x124 - 0xC0];
    unsigned int dwFlags124;                // 0x124
};
struct Client_140391430 { int nClientId; };
struct PlayerData_140391430 { char pad00[0xF0]; Client_140391430* pClient; };
struct Quest_140391430
{
    int nId;                                // 0x000
    char pad004[0xC4 - 4];
    int nState;                             // 0x0C4
    char pad0C8[0x2F0 - 0xC8];
    int nFlagRow;                           // 0x2F0
    char pad2F4[0x310 - 0x2F4];
    Quest_140391430* pNext;                 // 0x310
};
struct QuestList_140391430 { Quest_140391430* pFirst; };
struct Game { char pad0000[0x21D8]; QuestList_140391430* pQuests; };
struct ObjectOperation_140391430
{
    Game* pGame;                            // 0x00
    D2UnitStrc* pObject;                    // 0x08
    D2UnitStrc* pPlayer;                    // 0x10
};
struct Packet_140391430
{
    unsigned char nCommand;
    unsigned char nValue;
};
struct PacketCtor_140391430
{
    PacketCtor_140391430(unsigned char a, unsigned char b) : nCommand(a), nValue(b) {}
    unsigned char nCommand;
    unsigned char nValue;
};
struct Owner_14030DF30;
struct Unit_14030DF30;
void* sub_000000014030DF30(Owner_14030DF30* pOwner, Unit_14030DF30* pUnit);   // 0x000000014030DF30
void sub_00000001402AA2B0(D2UnitStrc* unit);   // 0x00000001402AA2B0
void sub_0000000140338100(Game*g,D2UnitStrc*u,int destination,int tile);   // 0x0000000140338100
struct Target_14035EB80;
void sub_000000014035FA10(Target_14035EB80* pTarget);   // 0x000000014035FA10

struct StringRange_14035EB80
{
    const char* pBegin;
    const char* pEnd;
};
struct IEventSink_14035EB80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_14035EB80* pName);
};
extern char g_0000000141A04A30[];   // 0x0000000141A04A30
extern int g_dwBitMasks[];   // 0x000000014165ABB0

__forceinline Quest_140391430* FindQuest_140391430(Game* pGame, int nId)
{
    if (pGame->pQuests)
    {
        for (Quest_140391430* pQuest = pGame->pQuests->pFirst; pQuest; pQuest = pQuest->pNext)
        {
            if (pQuest->nId == nId)
                return pQuest;
        }
    }
    return nullptr;
}
__forceinline Client_140391430* GetClient_140391430(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 0)
        return pUnit->pPlayerData->pClient;
    return nullptr;
}
__forceinline void SetFlag_140391430(unsigned char* pFlags, int nBit)
{
    pFlags[nBit >> 3] |= (unsigned char)g_dwBitMasks[nBit & 7];
}

__forceinline void Speak_140391430(D2UnitStrc* pPlayer)
{
    D2_ASSERT(pPlayer);
    pPlayer->pSoundSync = pPlayer;
    pPlayer->nSoundId = 0x14;
    sub_00000001402AA2B0(pPlayer);
    pPlayer->dwFlags124 |= 0x400;
}

__forceinline void Send_140391430(Client_140391430* pClient, const void* pData, unsigned long long nSize)
{
    if (pClient)
    {
        sub_000000014035FA10((Target_14035EB80*)pClient);
        StringRange_14035EB80 tRange = {(const char*)pData, (const char*)pData + nSize};
        ((IEventSink_14035EB80*)g_0000000141A04A30)->Send(pClient->nClientId, &tRange);
    }
}

__forceinline void SendPacket_140391430(Client_140391430* pClient, PacketCtor_140391430 tPacket) { Send_140391430(pClient, &tPacket, sizeof(tPacket)); }
__forceinline void SendPacketV_140391430(Client_140391430* pClient, unsigned char nCommand, unsigned char nValue)
{
    unsigned char aPacket[2];
    aPacket[0] = nCommand;
    aPacket[1] = nValue;
    Send_140391430(pClient, aPacket, 2);
}

// Operates the quest's object: sends the player on to level 0x6D when the quest's flags allow it, else makes the player speak.
// 0x0000000140391430
int sub_0000000140391430(ObjectOperation_140391430* p_pOperation)
{
    ObjectOperation_140391430*& pOperation = p_pOperation;   // non-original: read through a reference, for the register and home-slot order
    if (!pOperation->pObject || pOperation->pObject->mode != 2)
        return 0;
    int nResult = 0;
    Quest_140391430* const pQuest = FindQuest_140391430(pOperation->pGame, 0x24);
    if (pQuest->nState != 2)
        return 0;
    unsigned char** const ppFlags = (unsigned char**)sub_000000014030DF30((Owner_14030DF30*)pOperation->pGame, (Unit_14030DF30*)pOperation->pPlayer);
    if (ppFlags)
    {
    if (!((*ppFlags)[0x51] & 0x20))
    {
        Speak_140391430(pOperation->pPlayer);
    }
    else
    {
    struct { Game* pGame; D2UnitStrc* pPlayer; } tTo = {pOperation->pGame, pOperation->pPlayer};
    sub_0000000140338100(tTo.pGame, tTo.pPlayer, 0x6D, 0);
    D2UnitStrc* const pTarget = pOperation->pPlayer;
    if (pTarget && pTarget->dwUnitType == 0)
    {
        unsigned char aPacket[2] = {0x61, 0x07};
        Send_140391430(pTarget->pPlayerData->pClient, aPacket, 2);
    }
    SetFlag_140391430(*ppFlags, pQuest->nFlagRow * 16 + 10);
        nResult = 1;
    }
    return nResult;
    }
    FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0);
    exit(-1);
}
