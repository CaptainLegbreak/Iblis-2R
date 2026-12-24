#include <emmintrin.h>
// non-original: intrinsic16B integer rectangle storage view preserves the observed scalar fields without a compiler-generated /GS buffer classification.
struct Grid_140264F90{int x,y,width,height;char gap[0x10];unsigned short* cells;};
struct D2ActiveRoomStrc{D2ActiveRoomStrc** adjacent;char gap8[0x30];Grid_140264F90* grid;unsigned count;char gap44[0x3C];int x,y,width,height;};
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc*,int,int); // 0x0000000140255D60
// iblis: differs full room layout from verified29DA80 definition extended with observed collision-grid pointer38; Room_140263330 in other callers is a compatible prefix view of this physical room pointer.
using Rect_140264F90=__m128i;
typedef D2ActiveRoomStrc Room;typedef __m128i Box;
void sub_00000001402638A0(Room*,Box*,int); // 0x00000001402638A0
void sub_0000000140264E10(D2ActiveRoomStrc*,int,int,unsigned); // 0x140264E10
// 0x140264680
void sub_0000000140264680(D2ActiveRoomStrc* room,int x,int y,int mode,unsigned flags){switch(mode){case 1:{auto found=COLLISION_GetRoomBySubTileCoordinates(room,x,y);if(!found)return;auto grid=found->grid;if(!grid)return;auto cells=grid->cells;if(!cells)return;long long row=(y-grid->y)*grid->width;long long column=x-grid->x;cells[row+column]|=(unsigned short)flags;return;}case 2:sub_0000000140264E10(room,x,y,flags);return;case 3:{Rect_140264F90 rect;rect.m128i_i32[0]=x-1;rect.m128i_i32[2]=x+1;rect.m128i_i32[1]=y-1;rect.m128i_i32[3]=y+1;sub_00000001402638A0(room,&rect,flags);return;}default:return;}}
