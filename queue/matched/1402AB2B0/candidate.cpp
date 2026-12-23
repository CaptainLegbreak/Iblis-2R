struct D2CollisionGrid;
struct D2BoundingBoxStrc {int nLeft,nBottom,nRight,nTop;};
struct D2ActiveRoomStrc {char pad00[0x38];D2CollisionGrid* pCollisionGrid;};
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc*,int,int); // 0x000000014029DA80
// iblis: differs Same room pointer as Room_1402AB0A0; using D2ActiveRoomStrc from the exact submitted29DA80 definition.
unsigned short sub_00000001402AB110(D2CollisionGrid*,D2BoundingBoxStrc*,unsigned); // 0x00000001402AB110
int sub_00000001402AB1B0(D2ActiveRoomStrc*,D2BoundingBoxStrc*,D2BoundingBoxStrc*); // 0x00000001402AB1B0
// D2MOO D2Collision.cpp COLLISION_CheckCollisionMaskForBoundingBoxRecursively.
// 0x00000001402AB2B0
unsigned short sub_00000001402AB2B0(D2ActiveRoomStrc* room,D2BoundingBoxStrc* box,unsigned mask){
 room=COLLISION_GetRoomBySubTileCoordinates(room,box->nLeft,box->nBottom);
 if(room){if(auto grid=room->pCollisionGrid){D2BoundingBoxStrc bounds[3];int count=sub_00000001402AB1B0(room,box,bounds);if(count>0){unsigned short result=sub_00000001402AB110(grid,&bounds[0],mask);for(int i=1;i<count;++i)result|=sub_00000001402AB2B0(room,&bounds[i],mask);return result;}}}
 return 0x27;
}
