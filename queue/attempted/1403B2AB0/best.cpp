#include <string.h>
struct Game {char p0[0x106];unsigned char version;char p107[0x69];int frame;};
struct Event_1403B2AB0 {unsigned char type;char p1[0x17];int id;char p1c[0x1c];Event_1403B2AB0* next;};
struct Unit {char p0[0x148];Event_1403B2AB0* events;};
struct Record_1401B7560 {char aData[0x2ec];};
Record_1401B7560* sub_000000014006CD90(unsigned char,int); // 0x000000014006CD90
struct Object_1402019A0;
int sub_00000001402C1610(unsigned char,Object_1402019A0*,int,int,int); // 0x00000001402C1610
struct Game_140335020;struct Unit_140335020;
void sub_0000000140335020(Game_140335020*,Unit_140335020*); // 0x0000000140335020
// non-original: Event shares the proven generic unit-node physical header used by removal.
inline void Remove_1403B2AB0(Game* g,Event_1403B2AB0* e){sub_0000000140335020(reinterpret_cast<Game_140335020*>(g),reinterpret_cast<Unit_140335020*>(e));}
void sub_0000000140336780(Game*,Unit*,int,unsigned,int,int,int); // 0x0000000140336780
inline int Field_1403B2AB0(Record_1401B7560* p){int v;memcpy(&v,p->aData+0x180,4);return v;}
inline bool Flag_1403B2AB0(Record_1401B7560* p,unsigned bit){return (unsigned char)((unsigned char)p->aData[0x24]>>bit)&1;}
// 0x00000001403B2AB0
int sub_00000001403B2AB0(Game* game,Unit* unit,int id,int level,int extra,int all){
 auto record=sub_000000014006CD90(game->version,id);if(!record)return 0;
 if(!Flag_1403B2AB0(record,6)&&!Flag_1403B2AB0(record,5))return 0;
 int interval=sub_00000001402C1610(game->version,reinterpret_cast<Object_1402019A0*>(unit),Field_1403B2AB0(record),id,level);int maximum=5;if(interval>maximum)maximum=interval;interval=maximum;
 int next=game->frame-1+interval;next-=next%interval;
 if(all){id=-1;if(unit)for(auto e=unit->events;e;){auto next=e->next;if(e->type==8&&e->id==id)Remove_1403B2AB0(game,e);e=next;}level=extra;extra=0;}
 else if(unit)for(auto e=unit->events;e;){auto next=e->next;if(e->type==8&&(!id||e->id==id))Remove_1403B2AB0(game,e);e=next;}
 sub_0000000140336780(game,unit,8,next+1,id,level,extra);return 1;
}
