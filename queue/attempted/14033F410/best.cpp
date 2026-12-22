#include "D2Assert.h"
// Handles a 9-byte client message carrying two ints: rejects a wrong size (3) or a first value of 6 or more (2),
// runs the check 0x14033D020, then hands both values and the player's first free handler of kind 0 to 0x14033E820.
struct D2GameStrc;
struct Handler_14033F410
{
    short* pKind;                           // 0x00
    Handler_14033F410* pNext;               // 0x08
    char aUnknown10[0x44 - 0x10];
    int nSlot;                              // 0x44
};
struct PlayerData_14033F410
{
    Handler_14033F410* pHandlers;           // 0x00
};
struct D2UnitStrc_14033F410
{
    char pad000[0x100];
    PlayerData_14033F410* pPlayerData;            // 0x100
};
int sub_000000014033D020(D2GameStrc* pGame, D2UnitStrc_14033F410* pUnit, unsigned int nFirst, int nSecond);   // 0x000000014033D020
int sub_000000014033E820(D2GameStrc* pGame, D2UnitStrc_14033F410* pUnit, unsigned int nFirst, int nSecond, void* pHandler, int nA, int nB);   // 0x000000014033E820

#pragma pack(push, 1)
struct Packet_14033F410
{
    unsigned char nId;                      // 0x00
    unsigned int nFirst;                    // 0x01
    int nSecond;                            // 0x05
};
#pragma pack(pop)

// 0x000000014033F410
unsigned char sub_000000014033F410(D2GameStrc* pGame, D2UnitStrc_14033F410* pUnit, Packet_14033F410* pPacket, int nSize)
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
            nResult = sub_000000014033D020(pGame, pUnit, nFirst, nSecond);
            if (nResult)
                return nResult;
            {
                D2_ASSERT(pUnit);
                if (pUnit->pPlayerData)
                {
                    for (Handler_14033F410* pHandler = pUnit->pPlayerData->pHandlers; pHandler; pHandler = pHandler->pNext)
                    {
                        if (*pHandler->pKind == 0 && pHandler->nSlot == -1)
                            return sub_000000014033E820(pGame, pUnit, nFirst, nSecond, pHandler, 0, 1);
                    }
                }
                return 1;
            }
        }
    }
    return nResult;
}
