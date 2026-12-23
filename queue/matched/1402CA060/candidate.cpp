#include <vcruntime_new.h>
// Full primary DrlgRoom.cpp724, Distance575 and AddWarpRoomTile231.
struct Room;struct Coord{int x,y,w,h;};struct Owner_1402E6240;
struct Entry_1402FA4E0;
struct RoomTile{Room*room;RoomTile*next;int enabled;void*unselected;Entry_1402FA4E0*record;void*selected;};
struct Level{char prefix[0x1C8];Owner_1402E6240*drlg;char gap1d0[0x28];int id;};
struct Room{char prefix[0x48];Room*next;unsigned flags;char gap54[0xC];Coord coord;char gap70[8];RoomTile*warps;char gap80[0x10];Level*level;};
struct Data_1402E6240{int warp[8];};
Data_1402E6240* sub_00000001402E6240(unsigned char,Owner_1402E6240*,int); // 0x00000001402E6240
// iblis: differs this unit's own view of the types; same registers and sizes
Entry_1402FA4E0* sub_00000001402A1A60(unsigned char,int,char); // 0x00000001402A1A60
// iblis: differs this unit's own view of the types; same registers and sizes
void sub_00000001402C9FC0(Room*,Room*); // 0x00000001402C9FC0
// iblis: differs same near-array owner10 and Coord60 views as canonical Owner/Entry; full two-input API opaque.
struct HeapInit_1407D0100;HeapInit_1407D0100* sub_00000001407D0100(); // 0x00000001407D0100
// iblis: differs this unit's own view of the types; same registers and sizes
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100
struct Allocator{virtual void S0();virtual void*Allocate(unsigned long long,unsigned long long);};
inline void Distance(Coord*a,Coord*b,int*x,int*y){if(a->x<b->x)*x=b->x-a->w-a->x;else *x=a->x-b->w-b->x;if(a->y<b->y)*y=b->y-a->h-a->y;else *y=a->y-b->h-b->y;}
// Non-original result boundary joins the existing successful publication and return.
__forceinline int AddWarp(unsigned char v,Room*a,Room*b,unsigned char id){sub_00000001407D0100();auto tile=::new(reinterpret_cast<Allocator*>((char*)&allocator)->Allocate(sizeof(RoomTile),16))RoomTile();tile->room=b;tile->record=sub_00000001402A1A60(v,sub_00000001402E6240(v,a->level->drlg,a->level->id)->warp[id],'b');tile->enabled=1;tile->next=a->warps;a->warps=tile;return 1;}
inline int Impl_1402CA060(unsigned char version,Room*a,unsigned char id,Room*b,unsigned char flag,int direction)
{int result=0;int mask=1<<(flag+4);while(b){if(mask&b->flags){if(direction==-1){int x,y;Distance(&a->coord,&b->coord,&x,&y);if(x<6&&y<6){sub_00000001402C9FC0(a,b);result=1;}}else{sub_00000001402C9FC0(a,b);return AddWarp(version,a,b,id);}}b=b->next;}return result;}

// 0x00000001402CA060
int sub_00000001402CA060(unsigned char version,Room*a,unsigned char id,Room*b,unsigned char flag,int direction){
    return Impl_1402CA060(version, a, id, b, flag, direction);
}
