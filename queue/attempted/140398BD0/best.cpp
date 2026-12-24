extern "C" void* memset(void*,int,unsigned long long);
struct Game;struct Unit;
struct Point{int x,y;};
struct Level{char pad[0x1F8];int id;};struct RoomData{char pad[0x90];Level*level;};struct Room{char pad[0x18];RoomData*data;};
struct Path{unsigned short pad0,x,pad4,y;char pad8[0x18];Room*room;};struct StaticPath{Room*room;char pad8[8];Point coord;};
struct MissileData{char pad[0xC];short skill,level;};
struct Unit{int type,classId;unsigned id;int mode;MissileData*data;char pad18[0x20];union{Path*path;StaticPath*fixed;};char pad40[0xA8];int ownerType,ownerId;char padF0[0x38];unsigned flagsEx;int castId;};
struct D2MissileStrc{unsigned flags;Unit*owner;Unit*origin;Unit*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level;char pad44[0x18];int range;char pad60[8];int castId;char pad6C[0x2C];};
static_assert(sizeof(D2MissileStrc)==0x98,"descriptor");
Room* UNITS_GetRoom(Unit*); // 0x0000000140237CA0
Room* COLLISION_GetRoomBySubTileCoordinates(Room*,int,int); // 0x0000000140255D60
int RayTrace(Room*,const Point*,const Point*,unsigned); // 0x0000000140265650
Unit* Server(Game*,int,int); // 0x000000014032BC80
// iblis: differs actual owned caller passes byte batch count five, retaining all six source-known ordinary hook inputs.
void MissileBatch(Unit*,Unit**,unsigned char,Unit*,void*,unsigned short); // 0x00000001403A1210
Unit* Create(Game*,D2MissileStrc*); // 0x00000001403AEEA0
inline Unit*Owner(Game*g,Unit*u){if(!u)return nullptr;if(!(u->flagsEx&0x400))return nullptr;return Server(g,u->ownerType,u->ownerId);}
inline int Skill(Unit*u){if(u&&u->type==3){auto d=u->data;if(!d)return 0;return d->skill;}return 0;}
inline int LevelId(Unit*u){if(u&&u->type==3){auto d=u->data;if(!d)return 0;return d->level;}return 0;}
inline int Cast(Unit*u){if(!u)return -1;return u->castId;}
inline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return u->fixed->coord.x;default:if(u->path)return u->path->x;return 0;}}
inline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->fixed->coord.y;default:if(u->path)return u->path->y;return 0;}}
inline Room*RoomOf(Unit*u){switch(u->type){case 2:case 4:case 5:return u->fixed->room;default:if(u->path)return u->path->room;return nullptr;}}
inline int Add(int a,int b){return(int)((unsigned)a+(unsigned)b);}
inline int Distance(int max,int x,int y,Room*r,int dx,int dy){if(!r)return 0;if((int)((unsigned)dx*(unsigned)dx+(unsigned)dy*(unsigned)dy)>max)return 0;Point begin{x,y},end{Add(x,dx),Add(y,dy)};return !RayTrace(r,&begin,&end,4);}
inline bool Town(Room*r){int id=r->data->level->id;switch(id){case 1:case 40:case 75:case 103:case 109:return true;default:return false;}}
// Complete MissMode.cpp1243 source, modern cast propagation and initialized five-missile batch observed in this owned target. Integer sums/products use defined low32 hardware wrapping.
// 0x0000000140398BD0
void MISSMODE_CreateImmolationArrowHitSubmissiles(Game*g,Unit*u,int radius,int missileId,int range){
 if(!UNITS_GetRoom(u))return;
 range=range<0?0:range;
 D2MissileStrc params;memset(&params,0,sizeof(params));params.flags=1;params.owner=Owner(g,u);params.skill=Skill(u);params.level=LevelId(u);params.castId=Cast(u);params.missile=missileId;if(range)params.flags|=0x8000;
 const int originX=X(u),originY=Y(u);const int maxSq=(int)((unsigned)radius*(unsigned)radius);Unit*owner=Owner(g,u);Unit*batch[5]={};unsigned char count=0;
 for(int x=(int)(0u-(unsigned)radius);x<=radius;x=Add(x,1)){
  for(int y=(int)(0u-(unsigned)radius);y<=radius;y=Add(y,1)){
   const int px=Add(originX,x),py=Add(originY,y);
   if(Distance(maxSq,px,py,RoomOf(u),x,y)){
    Room*r=COLLISION_GetRoomBySubTileCoordinates(RoomOf(u),px,py);
    if(r&&!Town(r)){if(range)params.range=range;params.x=px;params.y=py;Unit*m=Create(g,&params);batch[count]=m;if(m)++count;}
   }
   if(count==5){MissileBatch(owner,batch,count,nullptr,nullptr,0);count=0;}
  }
 }
 if(count)MissileBatch(owner,batch,count,nullptr,nullptr,0);
}
