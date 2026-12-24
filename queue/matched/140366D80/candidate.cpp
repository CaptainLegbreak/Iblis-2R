#include <string.h>
template <class T> struct OneMember { T v; };
struct Game {char p0[0x106];unsigned char version;char p107[0x69];int frame;};
struct Event_140366D80 {unsigned char type;char p1[0x17];int id;char p1c[0x1c];Event_140366D80* next;};
struct Unit {char p0[0x148];Event_140366D80* events;};
struct Record_1401B7560 {char aData[0x2ec];};
Record_1401B7560* sub_0000000140067390(unsigned char,int); // 0x0000000140067390
struct Object_1401B5340;
int sub_000000014028D240(unsigned char,Object_1401B5340*,int,int,int); // 0x000000014028D240
struct Game_1402EB5B0;struct Unit_1402EB5B0;
void sub_00000001402EB5B0(Game_1402EB5B0*,Unit_1402EB5B0*); // 0x00000001402EB5B0
// non-original: Event shares the proven generic unit-node physical header used by removal.
inline void Remove_140366D80(Game* g,Event_140366D80* e){sub_00000001402EB5B0(reinterpret_cast<Game_1402EB5B0*>(g),reinterpret_cast<Unit_1402EB5B0*>(e));}
void EVENT_SetEvent(Game*,Unit*,int,unsigned,int,int,int); // 0x00000001402EC310
inline int Field_140366D80(Record_1401B7560* p){int v;memcpy(&v,p->aData+0x180,4);return v;}
inline bool Flag_140366D80(Record_1401B7560* p,unsigned bit){Record_1401B7560* const& pRef = p;
return (unsigned char)((unsigned char)pRef->aData[0x24]>>bit)&1;}
// 0x0000000140366D80
int sub_0000000140366D80(Game* game,Unit* unit,int nId,int level,int extra,int all){
 OneMember<int> id={nId};
 auto record=sub_0000000140067390(game->version,id.v);if(!record)return 0;
 if(!Flag_140366D80(record,6)&&!Flag_140366D80(record,5))return 0;
 int interval=sub_000000014028D240(game->version,reinterpret_cast<Object_1401B5340*>(unit),Field_140366D80(record),id.v,level);int maximum=5;if(interval>maximum)maximum=interval;interval=maximum;
 int next=game->frame-1+interval;next-=next%interval;
 if(all){id.v=-1;if(unit)for(auto e=unit->events;e;){auto next=e->next;if(e->type==8&&e->id==id.v)Remove_140366D80(game,e);e=next;}level=extra;extra=0;}
 else if(unit)for(auto e=unit->events;e;){auto next=e->next;if(e->type==8&&(!id.v||e->id==id.v))Remove_140366D80(game,e);e=next;}
 EVENT_SetEvent(game,unit,8,next+1,id.v,level,extra);return 1;
}
