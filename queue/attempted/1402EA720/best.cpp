#include "D2Assert.h"
#include <vcruntime_new.h>
typedef unsigned long long U64;
struct Coord{int x,y,w,h;};
struct Grid{int x,y,width,height,count;int gap14;U64*cells;int*rows;};
struct Unit{int mode,index,x;int gapC;Unit*next;void*ai;int type,y;unsigned spawned;};
struct File{char prefix[0x14];int width,height,walls,floors;int gap24;U64*types[4];U64*wall[4];char gap68[0x30];Unit*first;};
struct PresetRecord{char prefix[0x30];int scan,pops;char gap38[8];char files[6][60];};
struct Map{int definition,picked;PresetRecord*record;File*file;Coord coord;void*vertices;Grid grid;Unit*first;int initialized,popCount;int*indexes;int*subs;U64*orientations;Coord*locations;Map*next;U64 serial;};
struct Owner_1402CA680;struct Owner_1402E6240;
struct Info{int x,y,index;};struct Seed{unsigned low,high;};
struct Level{char prefix[0x24];Coord coord;Info info[32];char gap1B4[4];Level*next;Map*currentMap;Owner_1402CA680*drlg;char gap1D0[0x14];Seed seed;char gap1EC[0xC];int id,inactive,infoCount;};
struct Data_1402CA680{int vis[8];};struct Data_1402E6240{int warp[8];};
Data_1402CA680* sub_00000001402CA680(unsigned char,Owner_1402CA680*,int); // 0x00000001402CA680
Data_1402E6240* sub_00000001402E6240(unsigned char,Owner_1402E6240*,int); // 0x00000001402E6240
// iblis: differs actual leading datasetbyte source role; older contextvoid* views opaque; all three arguments retained.
void sub_00000001402E8900(unsigned char,File**,const char*); // 0x00000001402E8900
void sub_00000001402E9000(unsigned char,Map*,Seed*); // 0x00000001402E9000
void sub_0000000140301590(Grid*,U64); // 0x0000000140301590
void sub_0000000140301540(U64*,U64); // 0x0000000140301540
struct HeapInit_1407D0100;HeapInit_1407D0100* sub_00000001407D0100(); // 0x00000001407D0100
extern char g_0000000141D0B100[]; // 0x0000000141D0B100
struct Allocator{virtual void S0();virtual void*Allocate(U64,U64);};
template<class T>inline T* ZeroArray(int count,unsigned alignment){sub_00000001407D0100();const U64 n=static_cast<long long>(count);auto memory=reinterpret_cast<Allocator*>(g_0000000141D0B100)->Allocate(n*sizeof(T),alignment);return ::new(memory)T[n]();}
struct ObjectRecord{char prefix[0x127];unsigned char subclass;char tail[0x40];};
struct Tables{char prefix[0x1548];ObjectRecord*objects;U64 objectCount;};struct Slot{Tables*data;void*unused;};extern Slot g_0000000141E14C40[]; // 0x0000000141E14C40
inline Tables* GetTables(unsigned char version){D2_ASSERT(version>=1&&version<=3);return g_0000000141E14C40[version].data;}
inline ObjectRecord* Object(unsigned char v,int id){auto t=GetTables(v);U64 index=static_cast<unsigned>(id);D2_ASSERT(index<t->objectCount);return &t->objects[index];}
inline void Assign(Grid*g,U64*cells,Coord*c,int width,int*rows){g->width=c->w;g->height=c->h;g->cells=cells;g->rows=rows;int offset=0;for(int i=0;i<c->h;++i){rows[i]=offset;offset+=width;}}
inline U64 Cell(Grid*g,int x,int y){return g->cells[static_cast<long long>(g->rows[y])+x];}
inline void SetFlag(Grid*g,int x,int y,U64 flag){sub_0000000140301540(&g->cells[static_cast<long long>(g->rows[y])+x],flag);}
__forceinline void InitPops(Map*m,int n){m->popCount=n;for(int i=0;i<n;++i){auto c=&m->locations[i];int x1=c->x<c->w?c->x:c->w;int y1=c->y<c->h?c->y:c->h;int x2=c->x>c->w?c->x:c->w;int y2=c->y>c->h?c->y:c->h;c->x=x1+m->coord.x;c->y=y1+m->coord.y;c->w=x2-x1+1;c->h=y2-y1+1;m->indexes[i]=m->indexes[i]/4-1;}}
// Non-original publication boundary contains the complete primary five-case tile-info switch.
inline void AppendInfo(Level*level,Map*map,unsigned index,int sub,int x,int y){level->info[level->infoCount].x=x+map->coord.x;level->info[level->infoCount].y=y+map->coord.y;switch(index){case 30:level->info[level->infoCount].index=sub;break;case 31:level->info[level->infoCount].index=sub+5;break;case 32:level->info[level->infoCount].index=10;break;case 33:level->info[level->infoCount].index=11;break;case 34:level->info[level->infoCount].index=12;break;}++level->infoCount;}
// Complete primary Preset.cpp1652..1833; modern U64 flags/cells and orientation storage retained.
// 0x00000001402EA720
void sub_00000001402EA720(unsigned char version,Level*level,Grid*grid,U64 flags,Map*map,bool single){auto vis=sub_00000001402CA680(version,level->drlg,level->id)->vis;int warpFlag=0x10;for(int i=0;i<8;++i){if(vis[i]&&sub_00000001402E6240(version,reinterpret_cast<Owner_1402E6240*>(level->drlg),level->id)->warp[static_cast<unsigned char>(i)]==-1)flags|=static_cast<unsigned>(warpFlag);warpFlag<<=1;}sub_0000000140301590(grid,flags);const int scan=map->record->scan,pops=map->record->pops;int processed=0;if(!scan&&!pops)return;sub_00000001402E8900(version,&map->file,map->record->files[map->picked]);sub_00000001402E9000(version,map,&level->seed);D2_ASSERT(map->file->width==map->coord.w);D2_ASSERT(map->file->height==map->coord.h);if(pops){map->indexes=ZeroArray<int>(pops,4);map->subs=ZeroArray<int>(pops,4);map->orientations=ZeroArray<U64>(pops,8);map->locations=ZeroArray<Coord>(pops,4);}auto file=map->file;Coord coord={};Grid types={},walls={};int typeRows[256],wallRows[256];coord.w=file->width+1;coord.h=file->height+1;for(int layer=0;layer<file->walls;++layer){Assign(&types,file->types[layer],&coord,file->width+1,typeRows);Assign(&walls,file->wall[layer],&coord,file->width+1,wallRows);for(int y=0;y<file->height;++y)for(int x=0;x<file->width;++x){U64 type=Cell(&types,x,y),packed=Cell(&walls,x,y);unsigned index=static_cast<unsigned>(packed>>20)&0x3F;int sub=static_cast<unsigned char>(packed>>8);int upper=static_cast<unsigned>(packed)&0x80000000;if(type==10||type==11){if(scan&&index<=7&&(sub==0||sub==4||upper)){int gx=single?0:x/8,gy=single?0:y/8;SetFlag(grid,gx,gy,1ull<<(index+4));}if(pops&&index>=8&&index<=29){int counter=0;while(counter<processed){if(map->indexes[counter]==index){map->locations[counter].w=x;map->locations[counter].h=y;break;}++counter;}if(counter==processed){map->indexes[processed]=index;map->subs[processed]=sub;map->locations[processed].x=x;map->locations[processed].y=y;++processed;}}if(scan&&index>=30&&index<=33){AppendInfo(level,map,index,sub,x,y);}}}walls.cells=0;walls.rows=0;types.cells=0;types.rows=0;}if(pops)InitPops(map,processed);if(scan){for(auto unit=file->first;unit;unit=unit->next)if(unit->type==2&&unit->index<static_cast<int>(GetTables(version)->objectCount)&&Object(version,unit->index)->subclass&0x40){int gx=single?0:unit->x/5/8,gy=single?0:unit->y/5/8;SetFlag(grid,gx,gy,0x30000);}}}

