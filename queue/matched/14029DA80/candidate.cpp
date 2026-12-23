#include "D2Assert.h"
// Room coordinate membership and adjacency search, as D2MOO D2Dungeon.h.
struct D2ActiveRoomStrc { D2ActiveRoomStrc** ppAdjacent; char pad08[0x38]; unsigned nRooms; char pad44[0x3c]; int nX,nY,nWidth,nHeight; };
inline bool DungeonTestRoomGame(const D2ActiveRoomStrc* p,int x,int y){ return x>=p->nX && x<p->nX+p->nWidth && y>=p->nY && y<p->nY+p->nHeight; }
inline void DUNGEON_GetAdjacentRoomsListFromRoom(D2ActiveRoomStrc* p,D2ActiveRoomStrc*** rooms,unsigned* count){D2_ASSERT(p);*count=p->nRooms;*rooms=p->ppAdjacent;}
// 0x000000014029DA80
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* p,int x,int y){
 if(!p)return nullptr;
 if(DungeonTestRoomGame(p,x,y))return p;
 D2ActiveRoomStrc** rooms=nullptr; unsigned count=0; DUNGEON_GetAdjacentRoomsListFromRoom(p,&rooms,&count);
 for(unsigned i=0;i<count;++i){ auto adjacent=rooms[i]; if(adjacent&&DungeonTestRoomGame(adjacent,x,y))return adjacent; }
 return nullptr;
}
