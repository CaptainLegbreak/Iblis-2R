typedef unsigned long long U64;
struct Cache{char a[0x18];int style,sequence;};struct Tile{int screenX,screenY,x,y;char a10[8];unsigned flags;char a1c[4];Cache*cache;int type;char a2c[4];Tile*next;int popFlags;unsigned char red,green,blue,intensity;int popTick;};
struct Grid{char a[0x14];int floors,roofs;char a1c[0x24];Tile*floorData;};struct Drlg;struct Level{int type;unsigned flags;char a8[0x1C0];Drlg*drlg;char a1d0[0x28];int id;};
struct Entry_1402FA4E0{char a[0x2C];int id;char a30[0x20];int lit;char a54[8];unsigned char mode;};
struct Record_1402FA4E0{void*unused;Record_1402FA4E0*next;int enabled;Tile*unselected;Entry_1402FA4E0*entry;Tile*selected;};
struct Coord{int x,y;};struct Rect{int x,y,width,height;};struct Room{char a[0x50];unsigned flags;char a54[4];void*active;Rect coord;char a70[8];Record_1402FA4E0*warps;char a80[8];Grid*grid;Level*level;};
struct Data_1402E6240{int n0;};struct Owner_1402E6240;
Data_1402E6240* WarpInfo(unsigned char,Owner_1402E6240*,int); // 0x00000001402E6240
// iblis: differs olderopaquevoid*context is actualdatasetbyte proved exact258FD0/currentcaller; sameDrlgpointerprefix andarrayreturn, no bodychange.
Cache* sub_00000001402F9CB0(Room*,int,U64); // 0x00000001402F9CB0
void sub_00000001402FA4E0(unsigned char,Record_1402FA4E0*,int); // 0x00000001402FA4E0
int sub_00000001402FA360(unsigned char,Room*,Tile*,int,int,U64,Cache*); // 0x00000001402FA360
// iblis: differs actualU64packedflags replaces olderopaquevoid*view, fullseven-slot matchedInitTile physicalprefix/currentcaller retained, intresultdiscarded.
extern const Coord g_00000001417309E0[4]={{0,0},{1,0},{0,1},{1,1}}; // 0x00000001417309E0
__forceinline int Destination(unsigned char v,Level*l,unsigned char index){return reinterpret_cast<int*>(WarpInfo(v,reinterpret_cast<Owner_1402E6240*>(l->drlg),l->id))[index];}
__forceinline Tile* Floor(unsigned char v,Room*r,Tile**out,int x,int y,U64 packed,Cache*cache){auto grid=r->grid;Tile*tile=&grid->floorData[grid->floors];if(out){tile->next=*out;*out=tile;}else tile->next=nullptr;++grid->floors;sub_00000001402FA360(v,r,tile,x,y,packed,cache);return tile;}
inline int Style(Cache*c){return c->style;}inline int Sequence(Cache*c){return c->sequence;}
// FullprimaryRoomTile699..744+inlineFloor251 and DrlgWarp357. Independentcurrent2FB090 source/flow proves6actualslots and ONLYcallsite guardsstyle<8 beforethiswarp-arrayindex. No addednonempty/uninitializedassumption. Modernfirstwarpflag transitionalso marksLevel.flags40, observedlocalretaildelta; bothactualwritesretained. All4ordinaryAPIsopaque, existingTile72extent/matchedInitTile canonicalinputs.
// 0x00000001402FA7F0
void sub_00000001402FA7F0(unsigned char v,Room*r,int x,int y,U64 packed,int type){--x;--y;if(!(r->flags&0x800000))r->level->flags|=0x40;r->flags|=0x800000;Record_1402FA4E0*w=r->warps;int destination=Destination(v,r->level,(packed>>20)&0x3F);while(w&&w->entry->id!=destination)w=w->next;if(w){sub_00000001402FA4E0(v,w,type);if(w->entry->lit){const unsigned char sequence=static_cast<unsigned char>(packed>>8);for(int i=0;i<4;++i){unsigned next=((static_cast<unsigned>(sequence)<<12)|static_cast<unsigned>(i)|4u)<<8;const Coord*const offset=&g_00000001417309E0[i];Cache*c=sub_00000001402F9CB0(r,0,next);Tile*t=Floor(v,r,&w->selected,offset->x+x,offset->y+y,next,c);t->flags|=8;}Tile*t=r->grid->floorData;for(int i=0;i<r->grid->floors;++i){if(Style(t->cache)==sequence&&static_cast<unsigned>(Sequence(t->cache))<4){t->next=w->unselected;w->unselected=t;}++t;}}}}

// Non-original equivalent DWORD packing: combine the two fields above their common low-byte offset, then shift once; same bits for all actual byte sequence and four loop indices, no added accesses/operations.

// Equivalent actual Coord-array subobject view and explicit forward Tile cursor step; same read timing afterCache and same two independent loop increments.
