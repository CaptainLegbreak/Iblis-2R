// Complete MonsterUnique2019 antecedent; modern local placement retry and 64-byte spawn descriptor adaptation.
// Actual current eight inputs preserved; optional spawn context and unique-mode byte are labelled modern roles.
struct Game{char p0[0x106];unsigned char version;};struct Unit;struct Seed{unsigned low,high;};
struct Box{int x,y,w,h;int other[4];};
struct Room{char p0[0x80];Box box;Seed seed;};
struct Point{int x,y;};struct MonRecord{char p0[0x3D];unsigned char flags;};
struct SpawnArgs{Game*game;Room*room;void*owner;int id,mode,guid,x,y,search;unsigned short flags;unsigned short unknown32;unsigned unknown34;void*extra=nullptr;};
static_assert(sizeof(SpawnArgs)==64,"actual supported spawn descriptor");
MonRecord* MonStats(unsigned char,int); // 0x00000001400670E0
void FreeSpot(Room*,Point*,int,unsigned short,Room**); // 0x0000000140265C40
int FindSpawn(Game*,Room*,void*,int,int*,int*,int); // 0x0000000140314850
void JadeBoss(Game*,Unit*); // 0x00000001403D7B00
Unit* SpawnNormal(SpawnArgs*); // 0x00000001403E3D80
__forceinline unsigned Limited(Seed*s,int max){if(max<=0)return 0;unsigned long long n=s->high+0x6AC690C5ull*s->low;s->low=(unsigned)n;s->high=(unsigned)(n>>32);if(max&(max-1))return(unsigned)n%(unsigned)max;return(unsigned)n&(max-1);}
__forceinline Unit*Spawn(Game*g,Room*r,int x,int y,int guid,int id,int search,unsigned short flags,void*extra){SpawnArgs a;a.guid=guid;a.id=id;a.mode=1;a.room=r;a.game=g;a.search=search;a.owner=nullptr;a.flags=flags;a.x=x;a.y=y;a.extra=extra;return SpawnNormal(&a);}
__forceinline int TryRandom(Game*g,Room*r,int id,int*outX,int*outY){Box c;if(r)c=r->box;else c={};int x=c.x+1,y=c.y+1,w=c.w-1,h=c.h-1;Seed*seed=r?&r->seed:nullptr;for(int i=0;i<20;++i){int px=Limited(seed,w)+x;int py=Limited(seed,h)+y;if(Spawn(g,r,px,py,0,id,-1,1,nullptr)){*outX=px;*outY=py;return 1;}}return 0;}
// 0x00000001403D7CB0
Unit*sub_00000001403D7CB0(Game*g,Room*r,int x,int y,int guid,int id,void*extra,unsigned char special){
 if(!x&&!y){if(!FindSpawn(g,r,nullptr,id,&x,&y,1))return nullptr;}
 unsigned short flags=special?0x156A:0x562;auto row=MonStats(g->version,id);if(row&&(row->flags&64))flags|=128;
 auto unit=Spawn(g,r,x,y,guid,id,-1,flags,extra);
 if(!unit){unit=Spawn(g,r,x,y,guid,id,5,flags,extra);if(!unit){if(!TryRandom(g,r,id,&x,&y))return nullptr;unit=Spawn(g,r,x,y,guid,id,-1,flags,extra);if(!unit){Point p{x,y};Room*target;FreeSpot(r,&p,1,0x3C01,&target);if(!target)return nullptr;unit=Spawn(g,target,p.x,p.y,guid,id,-1,flags,extra);if(!unit)return nullptr;}}}
 JadeBoss(g,unit);return unit;
}
