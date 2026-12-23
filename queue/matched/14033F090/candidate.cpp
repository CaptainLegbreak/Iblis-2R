#include "D2Assert.h"
// Handles a 5-byte client message carrying a position (two words): rejects a wrong size (3), runs the throttle check
// 0x14033D1C0, which also returns the position to use, then hands it and the player's handler at +0x100 -> 0x10
// to 0x14033E4C0.
struct Game;
struct D2UnitStrc;
struct PlayerData_14033F090
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
};
struct D2UnitStrc_14033F090
{
    char pad000[0x100];
    PlayerData_14033F090* pPlayerData;      // 0x100
};
int sub_000000014033D1C0(Game* game,D2UnitStrc* unit,unsigned short x,unsigned short y,unsigned short* outX,unsigned short* outY); // 0x000000014033D1C0
struct Path_14033E760;
int sub_000000014033E4C0(Game* pGame, D2UnitStrc* pUnit, unsigned short nX, unsigned short nY, int bRun, Path_14033E760* pPath);   // 0x000000014033E4C0

#pragma pack(push, 1)
struct Packet_14033F090
{
    unsigned char nId;                      // 0x00
    unsigned short nX;                      // 0x01
    unsigned short nY;                      // 0x03
};
#pragma pack(pop)

// 0x000000014033F090
int sub_000000014033F090(Game* pGame, D2UnitStrc_14033F090* pUnit, Packet_14033F090* pPacket, int nSize)
{
    unsigned short nX = 0;
    unsigned short nY = 0;
    if (nSize != 5)
        return 3;
    int nResult = sub_000000014033D1C0(pGame, (D2UnitStrc*)pUnit, pPacket->nX, pPacket->nY, &nX, &nY);
    if (!nResult)
    {
        D2_ASSERT(pUnit);
        void* pHandler = pUnit->pPlayerData->p10;
        nResult = 1;
        if (pHandler)
            nResult = sub_000000014033E4C0(pGame, (D2UnitStrc*)pUnit, nX, nY, 1, (Path_14033E760*)pHandler);
    }
    return nResult;
}
