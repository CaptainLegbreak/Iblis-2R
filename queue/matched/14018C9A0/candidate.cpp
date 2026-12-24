#include "D2Assert.h"

struct Unit;
struct StatList;
struct StatRecord
{
    char _unk0x00[0x5];
    unsigned char bAnimate : 1;                        // +0x05
};
struct D2StatListStrc;
struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct Entry_14020EC20;
struct Unit_14020EC20;
Entry_14020EC20* sub_000000014020EC20(Unit_14020EC20* pUnit, int nState);   // 0x000000014020EC20
D2StatListStrc* AllocState(unsigned int nFlags, unsigned int nExpiry, int nUnitType, unsigned int nUnitId);   // 0x000000014020D7D0
void Merge(D2UnitStrc* pUnit, D2StatListStrc* pList, int nReset);   // 0x000000014020DFF0
StatRecord* sub_00000001400DD5D0(unsigned char, int);   // 0x00000001400DD5D0
int BaseStat(StatList*, int, StatRecord*);   // 0x000000014020BB00
int STATLIST_SetStatValue(unsigned char nVersion, StatList* pStatList, int nStat, int nValue, unsigned short nLayer);   // 0x000000014020E3E0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
void sub_0000000140224BB0(D2UnitStrc* pUnit);   // 0x0000000140224BB0
void Animation(D2UnitStrc*, const char*, int);   // 0x0000000140238EB0
extern const char g_0000000141568C30[];   // 0x0000000141568C30

struct Unit_14018C9A0
{
    int nType;                                         // +0x000
    int nClass;                                        // +0x004
    unsigned int dwUnitId;                             // +0x008
    char _unk0x00C[0x1BD - 0xC];
    unsigned char nVersion;                            // +0x1BD
};
struct List_14018C9A0
{
    char _unk0x00[0x20];
    int nState;                                        // +0x20
};
struct Room_14018C9A0
{
    char _unk0x00[0x44];
    int nDead;                                         // +0x44
};

// Sets a stat in a unit's state list, adding the list when the unit has none; a unit that changes to or from the dead
// mode is counted in its room.
// 0x14018C9A0
StatList* sub_000000014018C9A0(Unit_14018C9A0* pUnit, StatList* pList, int nState, int nStat, int nValue, unsigned short nLayer)
{
    if (!pUnit)
        return nullptr;
    const unsigned char nVersion = pUnit->nVersion;
    int nOld = nStat != 0xAC ? 0 : 4;
    if (!pList)
    {
        pList = reinterpret_cast<StatList*>(sub_000000014020EC20(reinterpret_cast<Unit_14020EC20*>(pUnit), nState));
        if (!pList)
        {
            pList = reinterpret_cast<StatList*>(AllocState(0, 0, pUnit->nType, pUnit->dwUnitId));
            if (pList)
                reinterpret_cast<List_14018C9A0*>(pList)->nState = nState;
            Merge(reinterpret_cast<D2UnitStrc*>(pUnit), reinterpret_cast<D2StatListStrc*>(pList), 1);
        }
        else
        {
            StatRecord* const pRecord = sub_00000001400DD5D0(nVersion, nStat);
            if (!pRecord)
                nOld = 0;
            else
                nOld = BaseStat(pList, (nStat << 16) + nLayer, pRecord);
        }
    }
    if (pList)
        STATLIST_SetStatValue(nVersion, pList, nStat, nValue, nLayer);
    if (nStat == 0xAC && pUnit->nType == 1 && static_cast<unsigned char>(nOld) != static_cast<unsigned char>(nValue))
    {
        Room_14018C9A0* const pRoom = reinterpret_cast<Room_14018C9A0*>(UNITS_GetRoom(reinterpret_cast<D2UnitStrc*>(pUnit)));
        if (pRoom)
        {
            if (static_cast<unsigned char>(nValue) == 2)
                ++pRoom->nDead;
            else if (static_cast<unsigned char>(nOld) == 2)
            {
                D2_ASSERT(pRoom->nDead > 0);
                --pRoom->nDead;
            }
            sub_0000000140224BB0(reinterpret_cast<D2UnitStrc*>(pUnit));
        }
    }
    const StatRecord* const pRecord = sub_00000001400DD5D0(nVersion, nStat);
    if (pRecord && pRecord->bAnimate)
        Animation(reinterpret_cast<D2UnitStrc*>(pUnit), g_0000000141568C30, 0);
    return pList;
}
