// Finds the room at a point, first next to the player's own room and then in the whole act; stops the game when there is none.
#include "D2Assert.h"
struct D2ActiveRoomStrc
{
    char pad00[0x80];
    int nSubtileX;                             // 0x80
    int nSubtileY;                             // 0x84
    int nSubtileWidth;                             // 0x88
    int nSubtileHeight;                            // 0x8C
    char pad90[0x20];
    D2ActiveRoomStrc* pRoomNext;            // 0xB0
};
struct D2UnitStrc;
struct Unit;
Unit* sub_000000014006B290(unsigned int nId);   // 0x000000014006B290
extern int g_PlayerIndex;   // 0x0000000141DD2314
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x0000000140255D60
struct Act_1400677B0
{
    char pad00[0x18];
    D2ActiveRoomStrc* pRoom;                // 0x18
};
struct Holder_1401F80B0;
extern Holder_1401F80B0* g_0000000141C790A8;   // 0x0000000141C790A8
int SStrPrintf(char* szBuffer, unsigned __int64 nBufferSize, const char* szFormat, ...);   // 0x0000000140B57420

inline bool IsInRoom(const D2ActiveRoomStrc* pRoom, int nX, int nY)
{
    return nX >= pRoom->nSubtileX && nX < pRoom->nSubtileX + pRoom->nSubtileWidth && nY >= pRoom->nSubtileY && nY < pRoom->nSubtileY + pRoom->nSubtileHeight;
}

// 0x00000001400677B0
D2ActiveRoomStrc* sub_00000001400677B0(int nX, int nY)
{
    D2UnitStrc* pPlayer = reinterpret_cast<D2UnitStrc*>(sub_000000014006B290(g_PlayerIndex));
    D2ActiveRoomStrc* pUnitRoom = nullptr;
    if (!nX && !nY)
        return nullptr;
    if (pPlayer)
    {
        pUnitRoom = UNITS_GetRoom(pPlayer);
        D2ActiveRoomStrc* pRoom = COLLISION_GetRoomBySubTileCoordinates(pUnitRoom, nX, nY);
        if (pRoom)
            return pRoom;
    }
    Act_1400677B0* pAct = reinterpret_cast<Act_1400677B0*>(g_0000000141C790A8);
    if (pAct)
    {
        for (D2ActiveRoomStrc* pRoom = pAct->pRoom; pRoom; pRoom = pRoom->pRoomNext)
        {
            if (IsInRoom(pRoom, nX, nY))
                return pRoom;
        }
    }
    char szMessage[0x200];
    SStrPrintf(szMessage, sizeof(szMessage), "Unable to find room for unit...  hControlUnit:%p  hUnitRoom:%p  ghAct:%p  nX:%d  nY:%d", pPlayer, pUnitRoom, pAct, nX, nY);
    FOG_DisplayHalt(6, szMessage, FOG_GetReturnAddress(), 0);
    exit(-1);
}
