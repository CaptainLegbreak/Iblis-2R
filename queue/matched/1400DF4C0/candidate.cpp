#include <string.h>
#include "D2Assert.h"
typedef unsigned char uint8_t;
struct StatList;
struct StatRecord;
struct Event_1400CF410;
struct Unit_1400A65D0;
struct sub_000000014006DF60_Object;
struct D2UnitStrc
{
    int type;                               // 0x000
    char pad004[0x88 - 0x004];
    StatList* stats;                        // 0x088
    char pad090[0x1BD - 0x090];
    uint8_t version;                        // 0x1BD
};
struct Event_1400DF4C0
{
    int nX;                                 // 0x00
    int n04;                                // 0x04
    int nY;                                 // 0x08
    int n0C;                                // 0x0C
    int nMode;                              // 0x10
    int n14;                                // 0x14
    int nKind;                              // 0x18
    int n1C;                                // 0x1C
    int n20;                                // 0x20
    int n24;                                // 0x24
    __int64 n28;                            // 0x28
    __int64 n30;                            // 0x30
};
#pragma pack(push, 1)
struct Packet_1400DF4C0
{
    unsigned char nId;                      // 0x00
    int nUnitId;                            // 0x01
    unsigned short nX;                      // 0x05
    unsigned short nY;                      // 0x07
    unsigned char nMode;                    // 0x09
};
#pragma pack(pop)
void sub_00000001400B2F80(sub_000000014006DF60_Object* pObject, unsigned short nFirst, unsigned short nSecond, int nThird, int nFourth, int nFifth);   // 0x00000001400B2F80
// iblis: differs the packet's two coordinates reach it as 16-bit words, loaded straight into dx and r8w here
StatRecord* sub_00000001400DD5D0(uint8_t nVersion, int nId);   // 0x00000001400DD5D0
int sub_000000014020BB00(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB00
void STATLIST_SetUnitStat(D2UnitStrc* p, int stat, int value, unsigned short layer);   // 0x000000014020E5D0
void sub_00000001400D8320(int nEvent, Unit_1400A65D0* pUnit, void* pArg, int nValue);   // 0x00000001400D8320
void MONSTER_HandleMonsterCommand(int nEvent, D2UnitStrc* pUnit, void* pArg, int nValue);   // 0x00000001400BA4F0
void sub_00000001400CF410(int nEvent, D2UnitStrc* pUnit, Event_1400CF410* pEvent);   // 0x00000001400CF410

static __forceinline int STATLIST_GetUnitBaseStat(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    StatRecord* const pRecord = sub_00000001400DD5D0(pUnit->version, nStat);
    if (!pRecord || !pUnit->stats)
        return 0;
    return sub_000000014020BB00(pUnit->stats, (nStat << 16) + nLayer, pRecord);
}
static __forceinline void UNITS_HandleEvent(int nEvent, D2UnitStrc* pUnit, void* pArg, int nPlayerValue, int nMonsterValue)
{
    switch (pUnit->type)
    {
    case 0:
        sub_00000001400D8320(nEvent, (Unit_1400A65D0*)pUnit, pArg, nPlayerValue);
        break;
    case 1:
        MONSTER_HandleMonsterCommand(nEvent, pUnit, pArg, nMonsterValue);
        break;
    case 2:
        sub_00000001400CF410(nEvent, pUnit, (Event_1400CF410*)pArg);
        break;
    }
}

// The packet that stops a unit at a place, with the move it then makes.
// 0x00000001400DF4C0
void sub_00000001400DF4C0(D2UnitStrc* pUnit, const void* pData)
{
    D2_ASSERT(pUnit);
    if (!pData)
        return;
    const Packet_1400DF4C0* const pPacket = (const Packet_1400DF4C0*)pData;
    const unsigned short nX = pPacket->nX;
    const unsigned short nY = pPacket->nY;
    Event_1400DF4C0 tEvent;
    memset(&tEvent, 0, sizeof(tEvent));
    tEvent.nX = nX;
    tEvent.nY = nY;
    tEvent.nMode = pPacket->nMode;
    tEvent.nKind = 2;
    tEvent.n28 = 4;
    sub_00000001400B2F80((sub_000000014006DF60_Object*)pUnit, nX, nY, 0, 0, 0);
    STATLIST_SetUnitStat(pUnit, 0x148, STATLIST_GetUnitBaseStat(pUnit, 0x148, 0) + 1, 0);
    UNITS_HandleEvent(7, pUnit, &tEvent, 1, 0);
}
