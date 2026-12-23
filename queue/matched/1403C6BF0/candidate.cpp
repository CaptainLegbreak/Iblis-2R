#include "D2Assert.h"

struct Event
{
    unsigned char type;                     // 0x00
    char pad01[0x18 - 0x01];
    int nSkill;                             // 0x18
    char pad1C[0x38 - 0x1C];
    Event* next;                            // 0x38
};
struct Unit_140254A60;
struct Unit
{
    int type, classId, id, mode;
    char beforeEvents[0x148 - 0x10];
    Event* events;                          // 0x148
    char toVersion[0x1BD - 0x150];
    unsigned char tableIndex;               // 0x1BD
};
struct Game
{
    char before[0x106];
    unsigned char version;                  // 0x106
};
struct Record_1401B7560
{
    char pad00[0x24];
    unsigned char nFlags;                   // 0x24
    char pad25[0xA0 - 0x25];
    short nState;                           // 0xA0
};
Record_1401B7560* sub_000000014006CD90(unsigned char, int);   // 0x000000014006CD90
struct Tables
{
    char before[0x2D0];
    int stateCount;                         // 0x2D0
};
struct D2DataTablesSlotStrc
{
    Tables* pDataTables;
    void* unused;
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40
inline int StateCount(unsigned char v)
{
    D2_ASSERT(v >= 1 && v <= 3);
    return g_aDataTables[v].pDataTables->stateCount;
}

struct Entry_140254A60
{
    char p0[0x1C];
    int state;
    int id;
};
struct D2UnitStrc;
void sub_000000014029D1C0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x000000014029D1C0
Entry_140254A60* sub_0000000140254A60(Unit_140254A60*, int);   // 0x0000000140254A60
void sub_0000000140252850(unsigned char, void*);   // 0x0000000140252850
struct List;
void STATLIST_FreeStatList(unsigned char, List*);   // 0x0000000140253270
struct Game_140335020;
struct Unit_140335020;
void sub_0000000140335020(Game_140335020*, Unit_140335020*);   // 0x0000000140335020

// Ends the state a skill gave the unit: turns it off, frees its stat list, and drops the unit's matching
// skill-end events (all of them when nSkill is 0).
// 0x00000001403C6BF0
void sub_00000001403C6BF0(Game* g, Unit* u, int nSkill, int nSkillState)
{
    if (!u)
        return;
    Record_1401B7560* pRecord = sub_000000014006CD90(g->version, nSkillState);
    if (!pRecord || !(pRecord->nFlags & 0x20) || pRecord->nState < 0 || pRecord->nState >= StateCount(g->version))
        return;
    sub_000000014029D1C0((D2UnitStrc*)u, pRecord->nState, 0);
    Entry_140254A60* pEntry = sub_0000000140254A60((Unit_140254A60*)u, pRecord->nState);
    if (pEntry)
    {
        sub_0000000140252850(u->tableIndex, pEntry);
        if (pEntry->state >= 0)
            STATLIST_FreeStatList(g->version, (List*)pEntry);
    }
    for (Event* e = u->events; e;)
    {
        Event* next = e->next;
        if (e->type == 9 && (!nSkill || e->nSkill == nSkill))
            sub_0000000140335020((Game_140335020*)g, (Unit_140335020*)e);
        e = next;
    }
}
