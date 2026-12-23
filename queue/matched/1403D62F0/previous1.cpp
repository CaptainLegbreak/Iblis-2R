#include "D2Assert.h"
typedef unsigned char uint8_t;
struct StatList;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    unsigned char reserved[128];
    StatList* stats;                        // 0x88
    unsigned char padding[301];
    unsigned char tableIndex;               // 0x1BD
};
struct Record_14006CAE0
{
    char gap0[0x68];
    short nVelocity;                        // 0x68
};
struct D2StatChangeEventStrc
{
    D2UnitStrc* pUnit;                      // 0x00
    int nStat;                              // 0x08
    int nValue;                             // 0x0C
};
Record_14006CAE0* sub_000000014006CAE0(uint8_t nVersion, int nId);   // 0x000000014006CAE0
void sub_0000000140254130(unsigned char nTableIndex, StatList* pStats, int nStat, int nValue, unsigned short nLayer);   // 0x0000000140254130
char* sub_000000014028B4C0();   // 0x000000014028B4C0
// iblis: differs the registry is read here as raw bytes to reach its event list at 0x5C8
void sub_00000001400780C0(char* pTarget, const D2StatChangeEventStrc* pEvent);   // 0x00000001400780C0
// iblis: differs the payload it passes on is the caller's own event value; here a stat-change event

// For a player unit, sets stat 0x43 from the class record's speed: 0x800 / speed - 0x80, at least 10 and at most 100,
// then announces the stat change.
// 0x00000001403D62F0
void sub_00000001403D62F0(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return;
    Record_14006CAE0* pRecord = sub_000000014006CAE0(pUnit->tableIndex, pUnit->dwClassId);
    if (!pRecord || pRecord->nVelocity <= 0)
        return;
    int nValue = 0x800 / pRecord->nVelocity - 0x80;
    nValue = nValue > 10 ? nValue : 10;
    if (nValue < 100)
    {
        if (!nValue)
            return;
    }
    else
    {
        nValue = 100;
    }
    sub_0000000140254130(pUnit->tableIndex, pUnit->stats, 0x43, nValue, 0);
    if (nValue > 0)
    {
        D2StatChangeEventStrc tEvent = { pUnit, 0x43, nValue };
        sub_00000001400780C0(sub_000000014028B4C0() + 0x5C8, &tEvent);
    }
}
