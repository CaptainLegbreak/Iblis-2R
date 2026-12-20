// Source: DrlgRoom.cpp CollectNearRooms, SortRoomListByPosition, InitNearRooms.
// Modern pointer-array storage and level dirty flag are visible local extensions.
typedef unsigned long long U64;
struct Room; struct Coord { int x,y,w,h; };
struct Level { char pad0[4]; unsigned flags; char pad8[8]; Room* first; char pad18[0x1E0]; int id; };
struct RoomArray { Room** data; U64 count; };
struct Room { char pad0[0x10]; RoomArray near; char pad20[0x28]; Room* next; unsigned flags; char pad54[0xC]; Coord coord; char pad70[0x20]; Level* level; };
// iblis: differs - typed view of the same opaque pointer-array API independently
// established by matched 1402C9FC0; both physical arguments and void result retained.
void sub_00000001402CA6E0(RoomArray*, Room* const*); // 0x00000001402CA6E0
// iblis: differs same opaque pointer-array representation and two physical inputs as verified 1402C9FC0; typed Room view retains the actual pointer values, no callee body or clobber claim.
void sub_00000001402CA1D0(unsigned char,Room*,unsigned char); // 0x00000001402CA1D0
inline void Distance(Coord* a,Coord* b,int* x,int* y){if(a->x<b->x)*x=b->x-a->w-a->x;else *x=a->x-b->w-b->x;if(a->y<b->y)*y=b->y-a->h-a->y;else *y=a->y-b->h-b->y;}
inline int Far(Coord* a,Coord* b,int* x,int* y){Distance(a,b,x,y);return *x>=6 || *y>=6;}
inline bool Town(int id) { switch(id){case 1:case 40:case 75:case 103:case 109:return true;default:return false;} }
// 0x00000001402CA3E0
void sub_00000001402CA3E0(unsigned char version,Room* room)
{
    room->near.count=0;
    Room* current=room->level->first;
    while(current){
        int dx,dy;
        if(!Far(&room->coord,&current->coord,&dx,&dy)) sub_00000001402CA6E0(&room->near,&current);
        current=current->next;
    }
    U64 count=room->near.count;
    Room** data=room->near.data;
    if(count>1){
        U64 last=count-1;
        for(U64 pass=last;pass;--pass){
            U64 i=0;
            do{
                Room* next=data[i+1]; Room* prev=data[i];
                if(prev->coord.x>=next->coord.x+next->coord.w || prev->coord.y>=next->coord.y+next->coord.h){data[i]=next;data[i+1]=prev;}
            }while(++i<last);
        }
    }
    if(room->flags&0xFF0){
        int flags=0x10; unsigned char warp=0;
        do{if((flags&room->flags)&&room->level->id!=133)sub_00000001402CA1D0(version,room,warp); flags<<=1;++warp;}while(flags&0xFF0);
    }
    if(!Town(room->level->id)){
        for(U64 i=0;i<room->near.count;++i){
            if(Town(room->near.data[i]->level->id)){
                unsigned flags=room->flags;
                if(!(flags&0x800000))room->level->flags|=0x40;
                room->flags|=0x800000;
                return;
            }
        }
    }
}



