#include <string.h>
template <class T> struct OneMember { T v; };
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
void EVENT_SetEvent(Game*,Unit*,int,unsigned,int,int,int); // 0x0000000140336780
inline int Field_1403B2AB0(Record_1401B7560* p){int v;memcpy(&v,p->aData+0x180,4);return v;}
inline bool Flag_1403B2AB0(Record_1401B7560* p,unsigned bit){Record_1401B7560* const& pRef = p;
return (unsigned char)((unsigned char)pRef->aData[0x24]>>bit)&1;}
// 0x00000001403B2AB0
int sub_00000001403B2AB0(Game* game,Unit* unit,int nId,int level,int extra,int all){
 OneMember<int> id={nId};
 auto record=sub_000000014006CD90(game->version,id.v);if(!record)return 0;
 if(!Flag_1403B2AB0(record,6)&&!Flag_1403B2AB0(record,5))return 0;
 int interval=sub_00000001402C1610(game->version,reinterpret_cast<Object_1402019A0*>(unit),Field_1403B2AB0(record),id.v,level);int maximum=5;if(interval>maximum)maximum=interval;interval=maximum;
 int next=game->frame-1+interval;next-=next%interval;
 if(all){id.v=-1;if(unit)for(auto e=unit->events;e;){auto next=e->next;if(e->type==8&&e->id==id.v)Remove_1403B2AB0(game,e);e=next;}level=extra;extra=0;}
 else if(unit)for(auto e=unit->events;e;){auto next=e->next;if(e->type==8&&(!id.v||e->id==id.v))Remove_1403B2AB0(game,e);e=next;}
 EVENT_SetEvent(game,unit,8,next+1,id.v,level,extra);return 1;
}
