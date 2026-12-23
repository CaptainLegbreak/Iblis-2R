#include "D2Assert.h"
// Handles a 9-byte client message carrying two ints: rejects a wrong size (3) or a first value of 6 or more (2),
// runs the check 0x14033D020, then hands both values and the player's handler at +0x100 -> 0x10 to 0x14033E820.
struct D2GameStrc;
struct PlayerData_14033F210
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
};
struct D2UnitStrc_14033EBC0
{
    char pad000[0x100];
    PlayerData_14033F210* pPlayerData;            // 0x100
};
int sub_000000014033D020(D2GameStrc* pGame, D2UnitStrc_14033EBC0* pUnit, unsigned int nFirst, int nSecond);   // 0x000000014033D020
int sub_000000014033E820(D2GameStrc* pGame, D2UnitStrc_14033EBC0* pUnit, unsigned int nFirst, int nSecond, void* pHandler, int nA, int nB);   // 0x000000014033E820

#pragma pack(push, 1)
struct Packet_14033F210
{
    unsigned char nId;                      // 0x00
    unsigned int nFirst;                    // 0x01
    int nSecond;                            // 0x05
};
#pragma pack(pop)

// 0x000000014033F210
int sub_000000014033F210(D2GameStrc* pGame, D2UnitStrc_14033EBC0* pUnit, Packet_14033F210* pPacket, int nSize)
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
            if (!nResult)
            {
                D2_ASSERT(pUnit);
                void* pHandler = pUnit->pPlayerData->p10;
                nResult = 1;
                if (pHandler)
                    nResult = sub_000000014033E820(pGame, pUnit, nFirst, nSecond, pHandler, 1, 1);
            }
        }
    }
    return nResult;
}
