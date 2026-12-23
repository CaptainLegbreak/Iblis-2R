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
struct Entry_140254A60;
struct Unit_140254A60;
Entry_140254A60* sub_0000000140254A60(Unit_140254A60* pUnit, int nState);   // 0x0000000140254A60
D2StatListStrc* AllocState(unsigned int nFlags, unsigned int nExpiry, int nUnitType, unsigned int nUnitId);   // 0x0000000140253420
void Merge(D2UnitStrc* pUnit, D2StatListStrc* pList, int nReset);   // 0x0000000140253E30
StatRecord* sub_00000001400F94C0(unsigned char, int);   // 0x00000001400F94C0
int BaseStat(StatList*, int, StatRecord*);   // 0x0000000140250EA0
int STATLIST_SetStatValue(unsigned char nVersion, StatList* pStatList, int nStat, int nValue, unsigned short nLayer);   // 0x0000000140254220
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
void sub_000000014026BA30(D2UnitStrc* pUnit);   // 0x000000014026BA30
void Animation(D2UnitStrc*, const char*, int);   // 0x000000014027FE50
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

struct Unit_1401CEE70
{
    int nType;                                         // +0x000
    int nClass;                                        // +0x004
    unsigned int dwUnitId;                             // +0x008
    char _unk0x00C[0x1BD - 0xC];
    unsigned char nVersion;                            // +0x1BD
};
struct List_1401CEE70
{
    char _unk0x00[0x20];
    int nState;                                        // +0x20
};
struct Room_1401CEE70
{
    char _unk0x00[0x44];
    int nDead;                                         // +0x44
};

// Sets a stat in a unit's state list, adding the list when the unit has none; a unit that changes to or from the dead
// mode is counted in its room.
// 0x1401CEE70
StatList* sub_00000001401CEE70(Unit_1401CEE70* pUnit, StatList* pList, int nState, int nStat, int nValue, unsigned short nLayer)
{
    if (!pUnit)
        return nullptr;
    const unsigned char nVersion = pUnit->nVersion;
    int nOld = nStat != 0xAC ? 0 : 4;
    if (!pList)
    {
        pList = reinterpret_cast<StatList*>(sub_0000000140254A60(reinterpret_cast<Unit_140254A60*>(pUnit), nState));
        if (!pList)
        {
            pList = reinterpret_cast<StatList*>(AllocState(0, 0, pUnit->nType, pUnit->dwUnitId));
            if (pList)
                reinterpret_cast<List_1401CEE70*>(pList)->nState = nState;
            Merge(reinterpret_cast<D2UnitStrc*>(pUnit), reinterpret_cast<D2StatListStrc*>(pList), 1);
        }
        else
        {
            StatRecord* const pRecord = sub_00000001400F94C0(nVersion, nStat);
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
        Room_1401CEE70* const pRoom = reinterpret_cast<Room_1401CEE70*>(UNITS_GetRoom(reinterpret_cast<D2UnitStrc*>(pUnit)));
        if (pRoom)
        {
            if (static_cast<unsigned char>(nValue) == 2)
                ++pRoom->nDead;
            else if (static_cast<unsigned char>(nOld) == 2)
            {
                D2_ASSERT(pRoom->nDead > 0);
                --pRoom->nDead;
            }
            sub_000000014026BA30(reinterpret_cast<D2UnitStrc*>(pUnit));
        }
    }
    const StatRecord* const pRecord = sub_00000001400F94C0(nVersion, nStat);
    if (pRecord && pRecord->bAnimate)
        Animation(reinterpret_cast<D2UnitStrc*>(pUnit), g_00000001415F6C40, 0);
    return pList;
}
