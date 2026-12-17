#include "D2Assert.h"
struct Record_1400DD730{char aData[0x1cc];};Record_1400DD730*sub_00000001400DD730(unsigned char,int); // 0x1400DD730
struct Unit{unsigned type;char prefix4[0x1b9];unsigned char version;};
struct D2UnitStrc;struct D2ActiveRoomStrc;D2ActiveRoomStrc*UNITS_GetRoom(D2UnitStrc*); // 0x14027EBF0
int sub_00000001401B7730(Unit*,int*,int*); // 0x1401B7730
struct Room_1402AB0A0;unsigned short sub_00000001402AB0A0(Room_1402AB0A0*,int,int,int); // 0x1402AB0A0
struct D2BoundingBoxStrc{int nLeft,nBottom,nRight,nTop;D2BoundingBoxStrc(int left,int bottom,int width,int height):nLeft(left),nBottom(bottom),nRight(left+width-1),nTop(bottom+height-1){}};
unsigned short sub_00000001402AB2B0(D2ActiveRoomStrc*,D2BoundingBoxStrc*,unsigned); // 0x1402AB2B0
// non-original value constructor covers the same four proven bounding-box fields; no padding or extra storage. X/Y outputs remain unchanged while deriving local bounds.
// 0x1401BCA80
int sub_00000001401BCA80(Unit*u,int skillId){auto record=sub_00000001400DD730(u?u->version:0,skillId);auto room=UNITS_GetRoom(reinterpret_cast<D2UnitStrc*>(u));int x=0,y=0;D2_ASSERT(record);if(!room)return 0;sub_00000001401B7730(u,&x,&y);if(!x||!y)return 0;unsigned size=(unsigned char)record->aData[0x1b2];if(size<=1)return sub_00000001402AB0A0(reinterpret_cast<Room_1402AB0A0*>(room),x,y,5)==0;int half=size>>1;int left=x-half,bottom=y-half;D2BoundingBoxStrc box(left,bottom,(int)size,(int)size);return sub_00000001402AB2B0(room,&box,5)==0;}
