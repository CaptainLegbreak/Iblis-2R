// Complete primary MonsterMode918 SiegeBeastDeath; current source-known cached dimensions and eight-slot UseSkill preserved.
struct Game{char u0[0x106];unsigned char version;};struct Room;struct Event{unsigned char type;char u1[0x37];Event*next;};struct Path{char u0[0x18];};
struct Unit{int type,cls,id,mode;char u10[0x28];Path*path;char u40[0xa8];int ownerType,ownerId;char uf0[0x38];unsigned flagsEx;char u12c[0x1c];Event*events;char u150[0x28];int cachedType,cachedClass,sizeX,sizeY;};
struct Monster{char u0[0x1c4];short skill;char u1c6[0xe];unsigned char skillMode;};struct Coord{int x,y;};
Unit* Owner(Game*,int,int); // 0x1403772D0
// iblis: differs known actual owner lookup pointer aliases, allthree formals.
Monster* GetMon(unsigned char,int); // 0x14006CAE0
// iblis: differs realMonStats skill1C4/mode1D4 prefix.
int SizeX(Unit*); // 0x14027E550
int SizeY(Unit*); // 0x14027E600
Room* UNITS_GetRoom(Unit*); // 0x14027EBF0
// iblis: differs actual Unit/Room pointer aliases.
Room* FreeCoordinatesImpl(Room*,Coord*,Coord*,int,unsigned,unsigned,int,int,int); // 0x1402ACDB0
int Alignment(Unit*); // 0x140255080
// iblis: differs same actual unit identity as independently submitted255080; canonical int* consumes this Unit prefix.
int UseSkill(Game*,Unit*,unsigned char,int,Unit*,int,int,unsigned char); // 0x14042C430
void Kill(Game*,Unit*,int,int); // 0x140399A60
// iblis: differs actual same ordinary gameplay pointer arguments.
void RemoveEvent(Game*,Event*); // 0x140335020
// iblis: differs actual event/list node view of verified generic list-removal ABI; caller removes onlykind2 entries.
// Non-original nullable path-value boundary, same pointer and no additional uses.
inline Path* PathOf(Unit*u){if(u->path)return u->path;return nullptr;}
inline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return *reinterpret_cast<int*>(reinterpret_cast<char*>(u->path)+0x10);default:if(auto p=PathOf(u))return *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(p)+2);return 0;}}
inline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return *reinterpret_cast<int*>(reinterpret_cast<char*>(u->path)+0x14);default:if(auto p=PathOf(u))return *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(p)+6);return 0;}}
// Non-original meaningful cache boundary over the observed real four-DWORD type/class/size cache. No extra storage/reads.
inline int CachedSizeX(Unit*u){if(u->cachedType!=u->type||u->cachedClass!=u->cls){u->cachedClass=u->cls;u->cachedType=u->type;u->sizeX=SizeX(u);u->sizeY=SizeY(u);}return u->sizeX;}
inline Unit* GetOwner(Game*g,Unit*u){if(!u)return nullptr;if(!(u->flagsEx&0x400))return nullptr;return Owner(g,u->ownerType,u->ownerId);}
inline void DeleteEvents(Game*g,Unit*u,int kind){for(auto e=u->events;e;){auto next=e->next;if(e->type==kind)RemoveEvent(g,e);e=next;}}
// Actual primary Collisn1565 five-formal wrapper over full nine-slot implementation.
inline Room* FindFree(Room*r,Coord*c,int size,unsigned mask,int adjacent){return FreeCoordinatesImpl(r,c,nullptr,size,mask,mask,adjacent,50,1);}
// 0x00000001403E2980
void MONSTERMODE_HandleSiegeBeastDeath(Game*g,Unit*u){auto monster=GetOwner(g,u);if(monster){auto row=GetMon(g->version,monster->cls);if(row){Coord c;c.x=X(monster);c.y=Y(monster);const int free=FindFree(UNITS_GetRoom(monster),&c,CachedSizeX(monster),0x3c01,0)!=nullptr;if(Alignment(u)==0&&free&&UseSkill(g,monster,row->skillMode,row->skill,nullptr,c.x,c.y,0)){DeleteEvents(g,monster,2);}else Kill(g,monster,0,1);}}}
