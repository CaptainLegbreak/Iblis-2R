// Full MonsterUnique.cpp2192 BugLightning, current cooldown/cast-ID/initialization-selector representation.
struct Monster{char unknown[0x1a];unsigned short typeFlags;int lastFrame;};
struct Path{unsigned short unused,x,unused4,y;};struct StaticPath{char unknown[0x10];int x,y;};
struct StatList;struct StatRecord;
struct Unit{int type,classId,id,mode;Monster*monster;char gap18[0x20];union{Path*path;StaticPath*staticPath;};char gap40[0x48];StatList*stats;char gap90[0x12d];unsigned char version;};
struct Game{char gap[0x16c];int castId,frame;};
struct Record_1400DD5D0{char bytes[0x144];};
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char,int); // 0x00000001400DD5D0
int GetTotal(StatList*,int,StatRecord*); // 0x000000014020BB70
struct Params{unsigned flags;Unit*owner;Unit*origin;Unit*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char gap48[0x20];int castId;char gap6c[4];int initKind,initArg;char gap78[0x20];};
static_assert(sizeof(Params)==0x98,"verified missile parameter extent");
Unit* sub_00000001403AEEA0(Game*,Params*); // 0x00000001403AEEA0
// iblis: differs same physical two-slot game/98B missile-parameter ABI established by exact3FA610/3FA7D0.
// Complete actual primary four-direction constants, compared at their real current addresses.
const int XOffsets[4]={0,1,0,-1}; // 0x0000000141646A00
const int YOffsets[4]={-1,0,1,0}; // 0x00000001416303A0
inline Monster* Mon(Unit*u){if(u&&u->type==1)return u->monster;return nullptr;}
// Actual source coordinate getters were LTCG-inlined in retail, including inside the four-direction loop.
__forceinline int GetX(Unit*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->x;default:if(u->path)return u->path->x;return 0;}}
__forceinline int GetY(Unit*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->y;default:if(u->path)return u->path->y;return 0;}}
inline int Level(Unit*u){if(u){auto stats=u->stats;if(stats){auto record=sub_00000001400DD5D0(u->version,12);if(record)return GetTotal(stats,0xc0000,reinterpret_cast<StatRecord*>(record));}}return 0;}
// Full primary MonsterUnique.cpp2708 CastLightUniqueMissile; same actual modern parameter representation.
// 0x00000001403DC360
void sub_00000001403DC360(Game*g,Unit*u,int mod,int unique){
 if(!unique)return;
 auto mon=Mon(u);int last=mon?mon->lastFrame:0;int elapsed=g->frame-last;if(elapsed<0)elapsed=-elapsed;
 if(elapsed<10){mon=Mon(u);if(mon)mon->typeFlags&=~0x100;return;}
 mon=Mon(u);if(mon)mon->lastFrame=g->frame;
 mon=Mon(u);if(mon)mon->typeFlags|=0x100;
 int level=Level(u)/2;level=level<1?1:level;
 Params p={};p.flags=0x21;p.owner=u;p.x=GetX(u);p.y=GetY(u);p.level=level;p.missile=195;
 g->castId=g->castId==0x7ffffffe?1:g->castId+1;p.castId=g->castId;p.initKind=1;
 const int unitX=GetX(u),unitY=GetY(u);
 for(int i=0;i<4;++i){const int x=XOffsets[i]+unitX,y=YOffsets[i]+unitY;for(int j=0;j<2;++j){p.initArg=j;p.targetX=x;p.targetY=y;sub_00000001403AEEA0(g,&p);}}
}
