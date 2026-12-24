#include "D2Assert.h"
struct Event{unsigned char type;char beforeNext[0x38-1];Event*next;};
struct Unit{int type,classId,id,mode;char beforeEvents[0x148-0x10];Event*events;char toVersion[0x1BD-0x150];unsigned char version;};
struct Game{char before[0x106];unsigned char version;char toFrame[0x170-0x107];unsigned frame;};
struct Record_1400670E0{char beforeBase[0x32];short baseId;char rest[0x1FC-0x34];};
Record_1400670E0*sub_00000001400670E0(unsigned char,int); // 0x00000001400670E0
struct Game_1402EB5B0;struct Unit_1402EB5B0;
void sub_00000001402EB5B0(Game_1402EB5B0*,Unit_1402EB5B0*); // 0x00000001402EB5B0
void EVENT_SetEvent(Game*,Unit*,int,unsigned,int,int,int); // 0x00000001402EC310
struct Unit_14038C060;
struct ModeEntry_14038C060{void*start;void*update;void*end;int schedule;};
ModeEntry_14038C060*sub_000000014038C060(Unit_14038C060*,int); // 0x000000014038C060
void sub_00000001403D47E0(Game*,Unit*,int); // 0x00000001403D47E0
struct Tables{char before[0xF98];int monsterCount;};
struct D2DataTablesSlotStrc{Tables*pDataTables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
inline int MonsterCount(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].pDataTables->monsterCount;}
inline int ValidBase(Game*g,Unit*u){if(u->type!=1)return -1;int base=u->classId;auto record=sub_00000001400670E0(u->version,base);if(record)base=record->baseId;if(base<0||base>=MonsterCount(g->version))return -1;return base;}
inline void DeleteEventType(Game*g,Unit*u,int type){if(!u)return;for(auto e=u->events;e;){auto next=e->next;if(e->type==type)sub_00000001402EB5B0(reinterpret_cast<Game_1402EB5B0*>(g),reinterpret_cast<Unit_1402EB5B0*>(e));e=next;}}
inline void Schedule(Game*g,Unit*u){EVENT_SetEvent(g,u,2,g->frame+2,0,0,0);}
// Full primary Monster.cpp247; actual modern optional third-byte mode-schedule branch uses only alreadyverified ordinary callees.
// 0x000000014035F140
void sub_000000014035F140(Game*g,Unit*u,unsigned char force){if(!u)return;DeleteEventType(g,u,2);int mode=u->mode;if(mode==1){DeleteEventType(g,u,2);Schedule(g,u);}else if(mode==12||mode==0)return;
 // Non-original explicit signed16 physical class-result boundary: current retail tests MOVSX DI after source-derived full range validation; preserves all current low-word behavior, not a new helper-body identity claim.
 short base=(short)ValidBase(g,u);
 switch(base){case 110:case 118:case 136:case 247:DeleteEventType(g,u,2);Schedule(g,u);break;default:if(!force)return;auto record=sub_000000014038C060(reinterpret_cast<Unit_14038C060*>(u),mode);if(record&&record->schedule){sub_00000001403D47E0(g,u,2);return;}DeleteEventType(g,u,2);Schedule(g,u);break;}}


