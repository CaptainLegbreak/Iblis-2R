#include <vcruntime_new.h>
// Full primary DrlgRoom.cpp724, Distance575 and AddWarpRoomTile231.
struct Room;struct Coord{int x,y,w,h;};struct Owner_14029E430;
struct Entry_1402B26D0;
struct RoomTile{Room*room;RoomTile*next;int enabled;void*unselected;Entry_1402B26D0*record;void*selected;};
struct Level{char prefix[0x1C8];Owner_14029E430*drlg;char gap1d0[0x28];int id;};
struct Room{char prefix[0x48];Room*next;unsigned flags;char gap54[0xC];Coord coord;char gap70[8];RoomTile*warps;char gap80[0x10];Level*level;};
struct Data_14029E430{int warp[8];};
Data_14029E430* sub_000000014029E430(unsigned char,Owner_14029E430*,int); // 0x000000014029E430
// iblis: differs this unit's own view of the types; same registers and sizes
Entry_1402B26D0* sub_0000000140259D10(unsigned char,int,char); // 0x0000000140259D10
// iblis: differs this unit's own view of the types; same registers and sizes
void sub_0000000140280AE0(Room*,Room*); // 0x0000000140280AE0
// iblis: differs same near-array owner10 and Coord60 views as canonical Owner/Entry; full two-input API opaque.
struct HeapInit_14075F1C0;HeapInit_14075F1C0* sub_000000014075F1C0(); // 0x000000014075F1C0
// iblis: differs this unit's own view of the types; same registers and sizes
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0
struct Allocator{virtual void S0();virtual void*Allocate(unsigned long long,unsigned long long);};
inline void Distance(Coord*a,Coord*b,int*x,int*y){if(a->x<b->x)*x=b->x-a->w-a->x;else *x=a->x-b->w-b->x;if(a->y<b->y)*y=b->y-a->h-a->y;else *y=a->y-b->h-b->y;}
// Non-original result boundary joins the existing successful publication and return.
__forceinline int AddWarp(unsigned char v,Room*a,Room*b,unsigned char id){sub_000000014075F1C0();auto tile=::new(reinterpret_cast<Allocator*>((char*)&allocator)->Allocate(sizeof(RoomTile),16))RoomTile();tile->room=b;tile->record=sub_0000000140259D10(v,sub_000000014029E430(v,a->level->drlg,a->level->id)->warp[id],'b');tile->enabled=1;tile->next=a->warps;a->warps=tile;return 1;}
inline int Impl_140280B80(unsigned char version,Room*a,unsigned char id,Room*b,unsigned char flag,int direction)
{int result=0;int mask=1<<(flag+4);while(b){if(mask&b->flags){if(direction==-1){int x,y;Distance(&a->coord,&b->coord,&x,&y);if(x<6&&y<6){sub_0000000140280AE0(a,b);result=1;}}else{sub_0000000140280AE0(a,b);return AddWarp(version,a,b,id);}}b=b->next;}return result;}

// 0x0000000140280B80
int sub_0000000140280B80(unsigned char version,Room*a,unsigned char id,Room*b,unsigned char flag,int direction){
    return Impl_140280B80(version, a, id, b, flag, direction);
}
