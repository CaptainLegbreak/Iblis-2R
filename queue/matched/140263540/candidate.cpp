struct D2CollisionGrid;
struct D2BoundingBoxStrc {int nLeft,nBottom,nRight,nTop;};
struct D2ActiveRoomStrc {char pad00[0x38];D2CollisionGrid* pCollisionGrid;};
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc*,int,int); // 0x0000000140255D60
// iblis: differs Same room pointer as Room_140263330; using D2ActiveRoomStrc from the exact submitted29DA80 definition.
unsigned short sub_00000001402633A0(D2CollisionGrid*,D2BoundingBoxStrc*,unsigned); // 0x00000001402633A0
int sub_0000000140263440(D2ActiveRoomStrc*,D2BoundingBoxStrc*,D2BoundingBoxStrc*); // 0x0000000140263440
// D2MOO D2Collision.cpp COLLISION_CheckCollisionMaskForBoundingBoxRecursively.
// 0x0000000140263540
unsigned short sub_0000000140263540(D2ActiveRoomStrc* room,D2BoundingBoxStrc* box,unsigned mask){
 room=COLLISION_GetRoomBySubTileCoordinates(room,box->nLeft,box->nBottom);
 if(room){if(auto grid=room->pCollisionGrid){D2BoundingBoxStrc bounds[3];int count=sub_0000000140263440(room,box,bounds);if(count>0){unsigned short result=sub_00000001402633A0(grid,&bounds[0],mask);for(int i=1;i<count;++i)result|=sub_0000000140263540(room,&bounds[i],mask);return result;}}}
 return 0x27;
}
