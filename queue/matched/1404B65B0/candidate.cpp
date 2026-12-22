#include "D2Assert.h"
struct Game;
struct Unit;
struct PlayerData_1404B65B0 { char unk0x00[0xF0]; Unit* pBound; int nOwnerId; };
struct Unit
{
    int type, classId, id, mode;
    PlayerData_1404B65B0* pPlayerData;  // 0x10
    char gap18[0x290];
    Unit* pBoundUnit;                   // 0x2A8 (on the bound object)
};
struct UnitLink { char gap0[0x160]; };
struct D2ActiveRoomStrc;
struct RoomUnits_1404B65B0 { char gap0[0xA8]; Unit* pFirst; };
struct Room_1404B65B0 { RoomUnits_1404B65B0** ppNear; char gap8[0x38]; unsigned int nNear; };
D2ActiveRoomStrc* UNITS_GetRoom(Unit*);   // 0x000000014027EBF0
struct ModeChange
{
    void* reserved0;
    void* reserved1;
    Unit* unit;
    void* extra0;
    void* extra1;
    void* extra2;
};
void sub_00000001403E5120(Unit*, int, ModeChange*);   // 0x1403E5120
void sub_00000001403E4A40(Game*, ModeChange*, int);   // 0x1403E4A40

inline Unit* RoomNext(Unit* p) { return *(Unit**)((char*)p + 0x160); }

// Unless a player near the unit is bound to it, puts the unit into mode 0; returns whether it did.
// 0x00000001404B65B0
int sub_00000001404B65B0(Game* pGame, Unit* pUnit)
{
    unsigned long long nCount = 0;
    Room_1404B65B0* pRoom = (Room_1404B65B0*)UNITS_GetRoom(pUnit);
    D2_ASSERT(pRoom);
    unsigned int nNear = pRoom->nNear;
    RoomUnits_1404B65B0** ppNear = pRoom->ppNear;
    for (unsigned int i = 0; i < nNear; ++i)
    {
        RoomUnits_1404B65B0* pNear = ppNear[i];
        D2_ASSERT(pNear);
        for (Unit* p = pNear->pFirst; p; p = RoomNext(p))
        {
            if (p->type == 0)
            {
                PlayerData_1404B65B0* pData = p->pPlayerData;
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
    sub_00000001403E5120(pUnit, 0, &tChange);
    tChange.extra0 = nullptr;
    sub_00000001403E4A40(pGame, &tChange, 1);
    return 1;
}
