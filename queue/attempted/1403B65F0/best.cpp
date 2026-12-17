#include "D2Assert.h"
#include <emmintrin.h>
// Non-original partial collision/unit/record views. SSE-backed bounds retain the native no-cookie value classification.
struct D2ActiveRoomStrc;struct Unit{int type;};struct Game{char pad[0x106];unsigned char version;};struct Record_1400DD730{char aData[0x1cc];};
struct D2BoundingBoxStrc{int left,bottom,right,top;};struct Room_1402AB0A0;
Record_1400DD730* sub_00000001400DD730(unsigned char,int); // 0x00000001400DD730
D2ActiveRoomStrc* UNITS_GetRoom(Unit*); // 0x000000014027EBF0
// iblis: differs Unit is the same engine pointer represented by this minimal prefix view.
void sub_00000001403B4750(Game*,Unit*,int*,int*); // 0x00000001403B4750
unsigned short sub_00000001402AB0A0(Room_1402AB0A0*,int,int,int); // 0x00000001402AB0A0
unsigned short sub_00000001402AB2B0(D2ActiveRoomStrc*,D2BoundingBoxStrc*,unsigned); // 0x00000001402AB2B0
// 0x00000001403B65F0
int sub_00000001403B65F0(Game* game,Unit* unit,int id){auto record=sub_00000001400DD730(game->version,id);auto room=UNITS_GetRoom(unit);int x=0,y=0;D2_ASSERT(record);if(!room)return 0;sub_00000001403B4750(game,unit,&x,&y);if(!x||!y)return 0;int size=(unsigned char)record->aData[0x1b2];if(size<=1)return !sub_00000001402AB0A0((Room_1402AB0A0*)room,x,y,5);int left=x-(size>>1),bottom=y-(size>>1);__m128i bounds;auto box=(D2BoundingBoxStrc*)&bounds;box->left=left;box->bottom=bottom;box->top=bottom+size-1;box->right=left-1+size;return !sub_00000001402AB2B0(room,box,5);}
