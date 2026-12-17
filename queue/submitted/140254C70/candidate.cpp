#include "D2Assert.h"
struct StatList{char pad[0x1c];int flags;int state;char pad24[0x44];StatList*next;char pad70[0x60];StatList*first,*second;};
struct D2UnitStrc{char pad[0x88];StatList*stats;};
// Inline helper structure follows Iblis-Codex StatsEx.cpp GetStateFromStatListEx and FindStatListByFlag.
static __forceinline StatList* FindState(StatList*s,int state){if(!s)return nullptr;if(!state)return nullptr;auto p=(s->flags&0x80000000)?s->first:nullptr;while(p&&p->state!=state)p=p->next;if(p)return p;p=(s->flags&0x80000000)?s->second:nullptr;while(p){if(p->state==state)return p;p=p->next;}return nullptr;}
static __forceinline StatList* FindFlag(StatList*s,unsigned mask){if(s){if(s->flags&0x80000000)s=(mask&0x2000)?s->second:s->first;mask&=~0x2000u;while(s){if(mask&s->flags)return s;s=s->next;}}return nullptr;}
// 0x0000000140254C70
StatList* sub_0000000140254C70(D2UnitStrc*unit,int state,unsigned mask){D2_ASSERT(unit);auto stats=unit->stats;if(!stats||!(stats->flags&0x80000000))return nullptr;if(state)return FindState(stats,state);return FindFlag(stats,mask);}
