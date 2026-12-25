#include "D2Assert.h"
// Handles a 9-byte client message carrying two ints: rejects a wrong size (3) or a first value of 6 or more (2), runs the check 0x1402F2270,
// then hands both values and the player's first free handler of kind 0 to 0x1402F3AB0.
struct D2GameStrc;
struct Handler_1402F4220
{
    short* pKind;                           // 0x00
    Handler_1402F4220* pNext;               // 0x08
    char aUnknown10[0x4C - 0x10];
    int nSlot;                              // 0x4C
};
struct PlayerData_1402F4220
{
    Handler_1402F4220* pHandlers;           // 0x00
};
struct D2UnitStrc_1402F3E50
{
    char pad000[0x100];
    PlayerData_1402F4220* pPlayerData;      // 0x100
};
int sub_00000001402F2270(D2GameStrc* pGame, D2UnitStrc_1402F3E50* pUnit, unsigned int nFirst, int nSecond);   // 0x00000001402F2270
int sub_00000001402F3AB0(D2GameStrc* pGame, D2UnitStrc_1402F3E50* pUnit, unsigned int nFirst, int nSecond, void* pHandler, int nA, int nB);   // 0x00000001402F3AB0

#pragma pack(push, 1)
struct Packet_1402F3E50
{
    unsigned char nId;                      // 0x00
    unsigned int nFirst;                    // 0x01
    int nSecond;                            // 0x05
};
#pragma pack(pop)

inline Handler_1402F4220* GetFreeHandler(D2UnitStrc_1402F3E50* pUnit)
{
    D2_ASSERT(pUnit);
    if (pUnit->pPlayerData)
    {
        for (Handler_1402F4220* pHandler = pUnit->pPlayerData->pHandlers; pHandler; pHandler = pHandler->pNext)
        {
            if (*pHandler->pKind == 0 && pHandler->nSlot == -1)
                return pHandler;
        }
    }
    return nullptr;
}

// 0x00000001402F46A0
int sub_00000001402F46A0(D2GameStrc* pGame, D2UnitStrc_1402F3E50* pUnit, Packet_1402F3E50* pPacket, int nSize)
{
    int nResult;
    if (nSize != 9)
        nResult = 3;
    else
    {
        struct { unsigned int nFirst; int nSecond; } tArgs = { pPacket->nFirst, pPacket->nSecond };
        unsigned int nFirst = tArgs.nFirst;
        int nSecond = tArgs.nSecond;
        if (nFirst >= 6)
            nResult = 2;
        else
        {
            nResult = sub_00000001402F2270(pGame, pUnit, nFirst, nSecond);
            if (!nResult)
            {
                Handler_1402F4220* pHandler = GetFreeHandler(pUnit);
                if (!pHandler)
                    nResult = 1;
                else
                    nResult = sub_00000001402F3AB0(pGame, pUnit, nFirst, nSecond, pHandler, 0, 1);
            }
        }
    }
    return nResult;
}
