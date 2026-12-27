#include "D2Assert.h"
struct StatList;
struct D2UnitStrc
{
    char pad000[0x88];
    StatList* stats;                    // 0x088
    char pad090[0x12D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2GameStrc;
struct StatRecord;
struct Unit;
StatRecord* sub_00000001400DD5D0(unsigned char, int);   // 0x00000001400DD5D0
int GetTotal(StatList*,int,StatRecord*);   // 0x000000014020BB70
void PLAYERSTATS_AddVitalityPoints(D2UnitStrc* pUnit, int nPoints);   // 0x0000000140360550
void sub_000000014020E6B0(D2UnitStrc* pUnit, int nStat, int nValue);   // 0x000000014020E6B0
void sub_0000000140360400(D2UnitStrc* pUnit, int nPoints);   // 0x0000000140360400
void sub_0000000140262540(D2UnitStrc* pUnit);   // 0x0000000140262540
void ITEMMODE_RecalcEquippedItemStates(D2GameStrc* pGame, D2UnitStrc* pUnit, int nUnused);   // 0x00000001402D2280
#pragma pack(push, 1)
struct Packet_140306220
{
    unsigned char nId;                      // 0x00
    unsigned short nStat;                   // 0x01
    unsigned short nMore;                   // 0x03
};
#pragma pack(pop)
inline int GetStat_140306220(D2UnitStrc* pUnit, int nStat)
{
    if (!pUnit)
        return 0;
    StatList* stats = pUnit->stats;
    if (!stats)
        return 0;
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->nItemsTxtVersion, nStat);
    if (!pRecord)
        return 0;
    return GetTotal(stats, nStat << 16, pRecord);
}
inline void Spend_140306220(D2UnitStrc* pUnit, int nStat, int nPoints)
{
    sub_000000014020E6B0(pUnit, 4, -nPoints);
    sub_000000014020E6B0(pUnit, nStat, nPoints);
    sub_0000000140262540(pUnit);
}
inline bool SpendPoint_140306220(D2UnitStrc* pUnit, int nStat)
{
    if (!GetStat_140306220(pUnit, 4))
        return false;
    switch (nStat)
    {
    case 0:
        Spend_140306220(pUnit, 0, 1);
        break;
    case 1:
        sub_0000000140360400(pUnit, 1);
        break;
    case 2:
        Spend_140306220(pUnit, 2, 1);
        break;
    case 3:
        PLAYERSTATS_AddVitalityPoints(pUnit, 1);
        break;
    default:
        return false;
    }
    return true;
}

// The player spends stat points: one, and as many more as the packet asks for.
// 0x0000000140306220
int sub_0000000140306220(D2GameStrc* pGame, D2UnitStrc* pUnit, const Packet_140306220* pPacket, int nSize)
{
    D2_ASSERT(nSize == sizeof(Packet_140306220));
    const Packet_140306220 tPacket = *pPacket;
    const int nStat = tPacket.nStat;
    const int nMore = tPacket.nMore;
    int nLeft = nMore + 1;
    do
    {
        if (!SpendPoint_140306220(pUnit, nStat))
            break;
    } while (--nLeft);
    if (nLeft <= nMore)
    {
        ITEMMODE_RecalcEquippedItemStates(pGame, pUnit, 0);
        return 0;
    }
    return 1;
}
