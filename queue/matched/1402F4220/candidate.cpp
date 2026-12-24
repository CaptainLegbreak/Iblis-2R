#include "D2Assert.h"
// Handles a 5-byte client message carrying a position (two words): rejects a wrong size (3), runs the throttle check
// 0x1402F2410, which also returns the position to use, then hands it and the player's first free handler
// of kind 0 to 0x1402F3750.
struct Game;
struct D2UnitStrc;
struct Handler_1402F4220
{
    short* pKind;                           // 0x00
    Handler_1402F4220* pNext;               // 0x08
    char aUnknown10[0x4C - 0x10];
    int nSlot;                              // 0x44
};
struct PlayerData_1402F4220
{
    Handler_1402F4220* pHandlers;           // 0x00
};
struct D2UnitStrc_1402F4220
{
    char pad000[0x100];
    PlayerData_1402F4220* pPlayerData;      // 0x100
};
int sub_00000001402F2410(Game* game,D2UnitStrc* unit,unsigned short x,unsigned short y,unsigned short* outX,unsigned short* outY); // 0x00000001402F2410
struct Path_1402F39F0;
int sub_00000001402F3750(Game* pGame, D2UnitStrc* pUnit, unsigned short nX, unsigned short nY, int bRun, Path_1402F39F0* pPath);   // 0x00000001402F3750

#pragma pack(push, 1)
struct Packet_1402F4220
{
    unsigned char nId;                      // 0x00
    unsigned short nX;                      // 0x01
    unsigned short nY;                      // 0x03
};
#pragma pack(pop)

// 0x00000001402F4220
int sub_00000001402F4220(Game* pGame, D2UnitStrc_1402F4220* pUnit, Packet_1402F4220* pPacket, int nSize)
{
    unsigned short nX = 0;
    unsigned short nY = 0;
    if (nSize != 5)
        return 3;
    int nResult = sub_00000001402F2410(pGame, (D2UnitStrc*)pUnit, pPacket->nX, pPacket->nY, &nX, &nY);
    if (nResult)
        return nResult;
    D2_ASSERT(pUnit);
    if (pUnit->pPlayerData)
    {
        for (Handler_1402F4220* pHandler = pUnit->pPlayerData->pHandlers; pHandler; pHandler = pHandler->pNext)
        {
            if (*pHandler->pKind == 0 && pHandler->nSlot == -1)
                return sub_00000001402F3750(pGame, (D2UnitStrc*)pUnit, nX, nY, 0, (Path_1402F39F0*)pHandler);
        }
    }
    return 1;
}
