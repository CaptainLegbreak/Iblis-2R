#include "D2Assert.h"
// Handles a 9-byte client message carrying two ints: rejects a wrong size (3) or a first value of 6 or more (2),
// runs the check 0x1402F2270, then hands both values and the player's handler at +0x100 -> 0x10 to 0x1402F3AB0.
struct D2GameStrc;
struct PlayerData_1402F43E0
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
};
struct D2UnitStrc_1402F3E50
{
    char pad000[0x100];
    PlayerData_1402F43E0* pPlayerData;            // 0x100
};
int sub_00000001402F2270(D2GameStrc* pGame, D2UnitStrc_1402F3E50* pUnit, unsigned int nFirst, int nSecond);   // 0x00000001402F2270
int sub_00000001402F3AB0(D2GameStrc* pGame, D2UnitStrc_1402F3E50* pUnit, unsigned int nFirst, int nSecond, void* pHandler, int nA, int nB);   // 0x00000001402F3AB0

#pragma pack(push, 1)
struct Packet_1402F43E0
{
    unsigned char nId;                      // 0x00
    unsigned int nFirst;                    // 0x01
    int nSecond;                            // 0x05
};
#pragma pack(pop)

// 0x00000001402F43E0
int sub_00000001402F43E0(D2GameStrc* pGame, D2UnitStrc_1402F3E50* pUnit, Packet_1402F43E0* pPacket, int nSize)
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
                D2_ASSERT(pUnit);
                void* pHandler = pUnit->pPlayerData->p10;
                nResult = 1;
                if (pHandler)
                    nResult = sub_00000001402F3AB0(pGame, pUnit, nFirst, nSecond, pHandler, 1, 0);
            }
        }
    }
    return nResult;
}
