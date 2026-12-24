#include "D2Assert.h"
struct Game;
struct Unit;
struct PlayerData_14046A9A0 { char unk0x00[0xF0]; Unit* pBound; int nOwnerId; };
struct Unit
{
    int type, classId, id, mode;
    PlayerData_14046A9A0* pPlayerData;  // 0x10
    char gap18[0x260];
    Unit* pBoundUnit;                   // 0x2A8 (on the bound object)
};
struct UnitLink { char gap0[0x160]; };
struct D2ActiveRoomStrc;
struct RoomUnits_14046A9A0 { char gap0[0xA8]; Unit* pFirst; };
struct Room_14046A9A0 { RoomUnits_14046A9A0** ppNear; char gap8[0x38]; unsigned int nNear; };
D2ActiveRoomStrc* UNITS_GetRoom(Unit*);   // 0x0000000140237CA0
struct ModeChange
{
    void* reserved0;
    void* reserved1;
    Unit* unit;
    void* extra0;
    void* extra1;
    void* extra2;
};
void sub_000000014038CB80(Unit*, int, ModeChange*);   // 0x14038CB80
void sub_000000014038C4A0(Game*, ModeChange*, int);   // 0x14038C4A0

inline Unit* RoomNext(Unit* p) { return *(Unit**)((char*)p + 0x160); }

// Unless a player near the unit is bound to it, puts the unit into mode 0; returns whether it did.
// 0x000000014046A9A0
int sub_000000014046A9A0(Game* pGame, Unit* pUnit)
{
    unsigned long long nCount = 0;
    Room_14046A9A0* pRoom = (Room_14046A9A0*)UNITS_GetRoom(pUnit);
    D2_ASSERT(pRoom);
    unsigned int nNear = pRoom->nNear;
    RoomUnits_14046A9A0** ppNear = pRoom->ppNear;
    for (unsigned int i = 0; i < nNear; ++i)
    {
        RoomUnits_14046A9A0* pNear = ppNear[i];
        D2_ASSERT(pNear);
        for (Unit* p = pNear->pFirst; p; p = RoomNext(p))
        {
            if (p->type == 0)
            {
                PlayerData_14046A9A0* pData = p->pPlayerData;
                if (pData->pBound && pData->pBound->pBoundUnit == p)
                {
                    int nId = -1;
                    if (pUnit)
                        nId = pUnit->id;
                    if (pData->nOwnerId == nId)
                        ++nCount;
                }
            }
        }
    }
    if (nCount)
        return 0;
    ModeChange tChange;
    sub_000000014038CB80(pUnit, 0, &tChange);
    tChange.extra0 = nullptr;
    sub_000000014038C4A0(pGame, &tChange, 1);
    return 1;
}
