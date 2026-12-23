#include "D2Assert.h"

struct D2GameStrc { char p0[0x106]; unsigned char dataset; };
struct UnitEvent { unsigned char type; char p1[0x17]; int id; char p1C[0x1C]; UnitEvent* next; };
struct D2UnitStrc { char p0[0x148]; UnitEvent* events; char p150[0x6D]; unsigned char tableIndex; };
struct List;
struct Skill { char p0[0x29]; unsigned char flags; char p2A[0x76]; short state; };
struct Context { D2GameStrc* game; D2UnitStrc* unit; };
struct D2Tables { char gap[0x2D0]; int stateCount; };
struct D2DataTablesSlotStrc { D2Tables* tables; void* other; };
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40

void sub_000000014029D1C0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x000000014029D1C0
struct Unit_140254A60;
struct Entry_140254A60 { char p0[0x1C]; int flags; };
Entry_140254A60* sub_0000000140254A60(Unit_140254A60*, int);           // 0x0000000140254A60
void sub_0000000140252850(unsigned char, void*);            // 0x0000000140252850
void STATLIST_FreeStatList(unsigned char, List*);       // 0x0000000140253270
void sub_0000000140335020(D2GameStrc*, UnitEvent*);         // 0x0000000140335020

__forceinline D2Tables* GetTables(unsigned char n) { D2_ASSERT(n >= 1 && n <= 3); return g_aDataTables[n].tables; }

inline unsigned char TableIndex(D2UnitStrc* u) { if (!u) return 0; return u->tableIndex; }

// Removes the state a skill applied, then drops the unit's pending events of type 8 (all, or those with the given id).
// 0x00000001403B31D0
void sub_00000001403B31D0(Context* ctx, int id, Skill* pSkill)
{
    if (pSkill && (pSkill->flags & 0x40) && pSkill->state >= 0)
    {
        if (pSkill->state < GetTables(ctx->game->dataset)->stateCount)
        {
            sub_000000014029D1C0((D2UnitStrc*)ctx->unit, pSkill->state, 0);
            Entry_140254A60* list = sub_0000000140254A60((Unit_140254A60*)ctx->unit, pSkill->state);
            if (list)
            {
                sub_0000000140252850(TableIndex(ctx->unit), list);
                if (list->flags >= 0)
                    STATLIST_FreeStatList(ctx->game->dataset, (List*)list);
            }
        }
    }
    D2UnitStrc* unit = ctx->unit;
    D2GameStrc* game = ctx->game;
    if (unit)
    {
        UnitEvent* next;
        for (UnitEvent* e = unit->events; e; e = next)
        {
            next = e->next;
            if (e->type == 8 && (!id || e->id == id))
                sub_0000000140335020(game, e);
        }
    }
}
