#include "D2Assert.h"
struct Unit;struct Path{char gap[0x70];Unit*target;int type,guid;};struct Data{char gap[0x54];unsigned char location,page;};struct Unit{int type,classId,id,mode;Data*data;char gap18[0x20];Path*path;char gap40[0x120];Unit*next;char gap168[0x55];unsigned char version;};struct Game;struct Room{Room**adjacent;char gap8[0x38];int count;char gap44[0x64];Unit*first;};struct ItemRecord{char gap[0x12e];short type;};struct TypeRecord{char gap[0xa];unsigned char body;};
void Validate(Game*,Unit*); // 0x000000014032D070
// iblis: differs both actual ordinary target validation inputs retained.
Room* UNITS_GetRoom(Unit*); // 0x0000000140237CA0
int Collision(Unit*,Unit*,int); // 0x000000014023C470
unsigned Distance(Unit*,Unit*); // 0x00000001402817F0
bool Metal(Unit*); // 0x000000014024EDD0
ItemRecord* Item(unsigned char,int); // 0x0000000140214DE0
// iblis: differs ordinary item record physical prefix at12E.
TypeRecord* Type(unsigned char,int); // 0x0000000140226B90
// iblis: differs ordinary type record bodylocation byteA.
inline Path* GetPath(Unit*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
inline Unit* GetTarget(Path*p,Unit*u){if(!p)return nullptr;return p->target;}
inline void Adjacent(Room*r,Room***out,int*n){D2_ASSERT(r);*out=r->adjacent;*n=r->count;}
inline Unit* First(Room*r){D2_ASSERT(r);return r->first;}
inline bool HasLocation(Unit*u){return u&&u->type==4&&u->data&&u->data->location;}
inline unsigned char Page(Unit*u){if(u&&u->type==4&&u->data)return u->data->page;return 255;}
// Complete modern supported55FFF0 IronGolem startup and primarySkillNec584; ordinary adjacency/itemtable helpers inlined where current target has no calls.
// 0x000000014040ED40
int SKILLS_SrvSt20_IronGolem(Game*g,Unit*u,int skill,int level){Unit*item=nullptr;Validate(g,u);auto p=GetPath(u);if(!GetTarget(p,u))return 0;int type=6,guid=-1;p=GetPath(u);if(p){type=p->type;guid=p->guid;}if(type!=4||guid==-1)return 0;Room**rooms=nullptr;int count=0;Adjacent(UNITS_GetRoom(u),&rooms,&count);for(unsigned i=0;i<(unsigned)count;++i){for(auto t=First(rooms[i]);t;t=t->next){if(t->type==4&&t->id==guid)item=t;}}if(!item||Collision(u,item,0x804)||Distance(u,item)>50)return 0;if(!Metal(item))return 0;if(item->type!=4)return 0;if(HasLocation(item)&&Page(item)!=255)return 0;auto r=Item(item->version,item->classId);const int id=r?r->type:-1;auto t=Type(item->version,id);if(!t)return 0;const unsigned char loc=t->body;if(loc<1||loc>10)return 0;return 1;}
