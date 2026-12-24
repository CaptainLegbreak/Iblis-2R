// Non-original observed collision-grid and room prefix views; rectangle layout is canonical.
struct Grid{int x,y,width;char pad[0x14];unsigned short* cells;};struct D2ActiveRoomStrc{char pad[0x38];Grid* collision;};struct Room_140263330;// Non-original pointer-bearing alternative models observed16B rectangle storage without introducing a GS buffer.
union Rect_140264910{struct{int left,top,right,bottom;};void* pointerView;};
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc*,int,int); // 0x0000000140255D60
// iblis: differs actual submitted29DA80 definition uses D2ActiveRoomStrc* for input/return; old room-view declarations use Room_140263330*.
void sub_00000001402636B0(Room_140263330*,Rect_140264910*,int); // 0x00000001402636B0
// 0x0000000140264D50
void sub_0000000140264D50(D2ActiveRoomStrc* room,int x,int y,int width,int height,int mask){if(width<=0)return;if(height<=0)return;if(width==1&&height==1){auto found=COLLISION_GetRoomBySubTileCoordinates(room,x,y);if(!found||!found->collision||!found->collision->cells)return;auto grid=found->collision;long long index=(long long)(x-grid->x)+(long long)((y-grid->y)*grid->width);grid->cells[index]&=~(unsigned short)mask;}else{Rect_140264910 rect;x-=(unsigned)width>>1;rect.left=x;rect.right=x+width-1;y-=(unsigned)height>>1;rect.top=y;rect.bottom=y+height-1;sub_00000001402636B0((Room_140263330*)room,&rect,mask);}}
