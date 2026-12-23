using U64=unsigned long long;
struct D2RoomCollisionGridStrc{int x,y,width,height;char gap10[0x10];unsigned short*mask;};
struct D2ActiveRoomStrc{D2ActiveRoomStrc**ppAdjacent;char gap08[0x30];D2RoomCollisionGridStrc*grid;unsigned nRooms;char gap44[0x3c];int nX,nY,nWidth,nHeight;};
D2ActiveRoomStrc*COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc*,int,int); // 0x000000014029DA80
// iblis: differs Actual D2ActiveRoomStrc from the verified29DA80 definition is used, extending opaque offset38 with the observed collision-grid field; prior Room_1402AB0A0 declarations are weaker views of the same actual room.
static inline void Reset_2AC920(D2ActiveRoomStrc*room,int x,int y,unsigned mask){room=COLLISION_GetRoomBySubTileCoordinates(room,x,y);if(room){auto grid=room->grid;if(grid&&grid->mask){x-=grid->x;y-=grid->y;y*=grid->width;grid->mask[static_cast<long long>(y)+x]&=static_cast<unsigned short>(~mask);}}}
// Actual D2MOO D2Collision.cpp SMALL-size cross and ResetCollisionMask body; D2R formal mask is32-bit and index extends row/column separately.
// 0x00000001402AC920
void sub_00000001402AC920(D2ActiveRoomStrc*room,int x,int y,unsigned mask){Reset_2AC920(room,x-1,y,mask);Reset_2AC920(room,x,y,mask);Reset_2AC920(room,x+1,y,mask);Reset_2AC920(room,x,y-1,mask);Reset_2AC920(room,x,y+1,mask);}
