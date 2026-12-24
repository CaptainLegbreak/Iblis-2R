#include "D2Assert.h"
#include <emmintrin.h>
// Non-original partial collision/unit/record views. SSE-backed bounds retain the native no-cookie value classification.
struct D2ActiveRoomStrc;struct Unit{int type;};struct Game{char pad[0x106];unsigned char version;};struct Record_1400C5F30{char aData[0x1cc];};
struct D2BoundingBoxStrc{int left,bottom,right,top;};struct Room_140263330;
Record_1400C5F30* sub_00000001400C5F30(unsigned char,int); // 0x00000001400C5F30
D2ActiveRoomStrc* UNITS_GetRoom(Unit*); // 0x0000000140237CA0
// iblis: differs Unit is the same engine pointer represented by this minimal prefix view.
void sub_0000000140368A20(Game*,Unit*,int*,int*); // 0x0000000140368A20
unsigned short sub_0000000140263330(Room_140263330*,int,int,int); // 0x0000000140263330
unsigned short sub_0000000140263540(D2ActiveRoomStrc*,D2BoundingBoxStrc*,unsigned); // 0x0000000140263540
// 0x000000014036A8C0
int sub_000000014036A8C0(Game* game,Unit* unit,int id){auto record=sub_00000001400C5F30(game->version,id);auto room=UNITS_GetRoom(unit);int x=0,y=0;D2_ASSERT(record);if(!room)return 0;sub_0000000140368A20(game,unit,&x,&y);if(!x||!y)return 0;int size=(unsigned char)record->aData[0x1b2];if(size<=1)return !sub_0000000140263330((Room_140263330*)room,x,y,5);int left=x-(size>>1),bottom=y-(size>>1);__m128i bounds;auto box=(D2BoundingBoxStrc*)&bounds;box->left=left;box->bottom=bottom;box->top=bottom+size-1;box->right=left-1+size;return !sub_0000000140263540(room,box,5);}
