#include "D2Assert.h"

struct List
{
    char p0[0x1C];
    int state;                              // 0x1C
    int id;                                 // 0x20
    char p24[4];
    int owner;                              // 0x28
    char p2C[0x3C];
    List* next;                             // 0x68
};
struct Data_140254A60
{
    char p0[0x1C];
    int nState;                             // 0x1C
    char p20[0xB0];
    List* pFirstList;                           // 0xD0
    List* pSecondList;                          // 0xD8
};
struct Unit_140254A60
{
    char p0[0x88];
    Data_140254A60* pData;                  // 0x88
    char p90[0x12D];
    unsigned char version;                  // 0x1BD
};
struct Record_1401B7560
{
    char p0[0x1C8];
    int nMinimum;                           // 0x1C8
};
struct Unit;
struct StatList;
struct StatRecord;
struct Registry_14028B4C0;
Record_1401B7560* sub_000000014006CD90(unsigned char, int);   // 0x000000014006CD90
StatRecord* sub_00000001400F94C0(unsigned char, int);   // 0x00000001400F94C0
int GetTotal(StatList*, int, StatRecord*);   // 0x0000000140250F10
void AddStat(unsigned char, StatList*, int, int, unsigned short);   // 0x0000000140254130
void sub_0000000140254410(Unit* p, int stat, int value, unsigned short layer);   // 0x0000000140254410
Registry_14028B4C0* Events();   // 0x000000014028B4C0
void Notify(char* pTarget, const void* pEvent);   // 0x00000001400780C0
void sub_0000000140465BF0(Unit_140254A60* unit);   // 0x0000000140465BF0

struct StatIncrease
{
    Unit_140254A60* pUnit;
    int nStat;
    int nDifference;
};

inline List* FindIn(List* p, int id)
{
    for (; p; p = p->next)
        if (p->id == id)
            return p;
    return 0;
}
inline List* Find(Unit_140254A60* u, int id)
{
    D2_ASSERT(u);
    auto data = u->pData;
    if (!data)
        return 0;
    if (data->nState >= 0)
        return 0;
    if (auto p = FindIn(data->pFirstList, id))
        return p;
    return FindIn(data->pSecondList, id);
}
inline int UnitStat(Unit_140254A60* u, int stat, unsigned short layer)
{
    if (!u)
        return 0;
    auto stats = u->pData;
    if (!stats)
        return 0;
    auto record = sub_00000001400F94C0(u->version, stat);
    if (!record)
        return 0;
    return GetTotal(reinterpret_cast<StatList*>(stats), (stat << 16) + layer, record);
}
inline void AddUnitStat(Unit_140254A60* unit, int stat, int amount)
{
    if (!amount)
        return;
    D2_ASSERT(unit);
    AddStat(unit->version, reinterpret_cast<StatList*>(unit->pData), stat, amount, 0);
    if (amount > 0)
    {
        StatIncrease change = { unit, stat, amount };
        Notify(((char*)Events()) + 0x5c8, &change);
    }
}

// Takes life from a unit in state 114; the state ends when too little is left. 0 when the life didn't suffice.
// 0x0000000140465CB0
int sub_0000000140465CB0(Unit_140254A60* unit, int amount)
{
    const int owner = Find(unit, 114)->owner;
    if (UnitStat(unit, 6, 0) >= amount)
    {
        AddUnitStat(unit, 6, -amount);
        Record_1401B7560* record = sub_000000014006CD90(unit->version, owner);
        if (UnitStat(unit, 6, 0) < record->nMinimum << 8)
            sub_0000000140465BF0(unit);
        return 1;
    }
    sub_0000000140465BF0(unit);
    sub_0000000140254410(reinterpret_cast<Unit*>(unit), 6, 0x100, 0);
    return 0;
}
