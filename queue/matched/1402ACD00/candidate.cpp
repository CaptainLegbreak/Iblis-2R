#include <emmintrin.h>
// non-original: intrinsic16B integer rectangle storage view preserves the observed scalar fields without a compiler-generated /GS buffer classification.
struct Grid_1402ACD00{int x,y,width,height;char gap[0x10];unsigned short* cells;};
struct D2ActiveRoomStrc{D2ActiveRoomStrc** adjacent;char gap8[0x30];Grid_1402ACD00* grid;unsigned count;char gap44[0x3C];int x,y,width,height;};
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc*,int,int); // 0x000000014029DA80
// iblis: differs full room layout from verified29DA80 definition extended with observed collision-grid pointer38; Room_1402AB0A0 in other callers is a compatible prefix view of this physical room pointer.
using Rect_1402ACD00=__m128i;
typedef D2ActiveRoomStrc Room;typedef __m128i Box;
void sub_00000001402AB610(Room*,Box*,int); // 0x00000001402AB610
// Inferred collision-mask rectangle update, with direct one-cell fast path through actual room adjacency lookup.
// 0x1402ACD00
void sub_00000001402ACD00(D2ActiveRoomStrc* room,int x,int y,unsigned width,unsigned height,unsigned flags){if(width==1&&height==1){auto found=COLLISION_GetRoomBySubTileCoordinates(room,x,y);if(!found)return;auto grid=found->grid;if(!grid)return;auto cells=grid->cells;if(!cells)return;long long row=(y-grid->y)*grid->width;long long column=x-grid->x;cells[row+column]|=(unsigned short)flags;}else{Rect_1402ACD00 rect;rect.m128i_i32[0]=x-(width>>1);rect.m128i_i32[2]=width-1+rect.m128i_i32[0];rect.m128i_i32[1]=y-(height>>1);rect.m128i_i32[3]=height-1+rect.m128i_i32[1];sub_00000001402AB610(room,&rect,flags);}}
