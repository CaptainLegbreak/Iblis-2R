struct D2ActiveRoomStrc;
struct DynamicPath { char pad00[2]; unsigned short wPosX; char pad04[2]; unsigned short wPosY; };
struct StaticPath { char pad00[0x10]; int nXPos; int nYPos; };
struct Client_140337850 { char pad00[0xE]; unsigned short wFlags; };
struct PlayerData_140337850 { char pad00[0xF0]; Client_140337850* pClient; };
struct Unit
{
    int type;                               // 0x00
    char pad04[0x0C];
    PlayerData_140337850* pPlayerData;      // 0x10
    char pad18[0x20];
    union { DynamicPath* pDynamicPath; StaticPath* pStaticPath; };   // 0x38
    char pad40[0x128 - 0x40];
    unsigned int secondaryFlags;                  // 0x128
};
struct Game { char pad[0x5800]; unsigned long long nTick; };
struct Game_14032D230;

extern "C" __declspec(dllimport) unsigned long long __stdcall GetTickCount64();

D2ActiveRoomStrc* UNITS_GetRoom(Unit*); // 0x0000000140237CA0
void sub_00000001403353C0(Game* pGame, Unit* pUnit, int nX, int nY, D2ActiveRoomStrc* pRoom);   // 0x00000001403353C0
void sub_00000001403179E0(Game* pGame, Unit* pUnit);   // 0x00000001403179E0
void sub_00000001402C9DD0(Game* pGame);   // 0x00000001402C9DD0
void sub_000000014032D230(Game_14032D230*, Unit*, int); // 0x000000014032D230
void sub_000000014032C900(Unit*); // 0x000000014032C900
void sub_00000001403352C0(Game* pGame, Unit* pUnit);   // 0x00000001403352C0
void sub_000000014032D9E0(Game*, Unit*); // 0x000000014032D9E0

inline int GetX(Unit* pUnit)
{
    switch (pUnit->type)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nXPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosX;
        return 0;
    }
}
inline int GetY(Unit* pUnit)
{
    switch (pUnit->type)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nYPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
}

// 0x0000000140337850
void sub_0000000140337850(Game* pGame, Unit* pUnit)
{
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    sub_00000001403353C0(pGame, pUnit, GetX(pUnit), GetY(pUnit), pRoom);
    pUnit->secondaryFlags &= ~0x01000000;
    sub_00000001403179E0(pGame, pUnit);
    Client_140337850* pClient = pUnit->type == 0 ? pUnit->pPlayerData->pClient : 0;
    pClient->wFlags |= 8;
    if (pClient->wFlags & 4)
    {
        sub_00000001402C9DD0(pGame);
        pGame->nTick = GetTickCount64();
    }
    sub_000000014032D230((Game_14032D230*)pGame, pUnit, 17);
    sub_000000014032C900(pUnit);
    sub_00000001403352C0(pGame, pUnit);
    sub_000000014032D9E0(pGame, pUnit);
}
