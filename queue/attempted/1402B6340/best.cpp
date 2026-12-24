#include "D2Assert.h"
extern "C" void* memcpy(void*,const void*,unsigned long long);
extern "C" void* memset(void*,int,unsigned long long);
// Complete actual IDAStar.cpp390 room AABB wrapper; natural Win64 PathInfo from D2DrlgPresets111, Coords32 from D2Drlg54.
struct D2DrlgCoordsStrc {int nSubtileX,nSubtileY,nSubtileWidth,nSubtileHeight,nTileXPos,nTileYPos,nTileWidth,nTileHeight;};
struct Room {char pad[0x80];D2DrlgCoordsStrc coords;};
struct Point {unsigned short x,y;};
struct D2PathInfoStrc {Point start,target;Room*pStartRoom,*pTargetRoom;int unused;unsigned char field_14,pad1;unsigned short pad2;int dist;unsigned char score,pad3;unsigned short pad4;int type,size,pattern,mask;void* path;};
struct D2PathRoomsAABBStrc:D2DrlgCoordsStrc {
// Actual ordinary member search IDAStar.cpp299, all current two slots retained.
// 0x00000001402B5FC0
int PATH_IdaStar_ComputePathWithRooms(D2PathInfoStrc*);
};
__forceinline void DUNGEON_GetRoomCoordinates(Room*r,D2DrlgCoordsStrc*c){D2_ASSERT(c);if(!r){memset(c,0,sizeof(*c));return;}memcpy(c,&r->coords,sizeof(*c));}
// 0x00000001402B6340
int sub_00000001402B6340(D2PathInfoStrc* pPathInfo)
{
    pPathInfo->field_14 *= 2;
    D2PathRoomsAABBStrc tPathRoomsAABB;
    DUNGEON_GetRoomCoordinates(pPathInfo->pStartRoom, &tPathRoomsAABB);
    D2DrlgCoordsStrc tStartRoomCoords = tPathRoomsAABB;

    int nAABBHeight = 0;
    int nAABBWidth = 0;

    if (pPathInfo->pTargetRoom && pPathInfo->pStartRoom != pPathInfo->pTargetRoom)
    {
        D2DrlgCoordsStrc tTargetRoomCoords;
        DUNGEON_GetRoomCoordinates(pPathInfo->pTargetRoom, &tTargetRoomCoords);
        if (tTargetRoomCoords.nSubtileX < tStartRoomCoords.nSubtileX)
        {
            tPathRoomsAABB.nSubtileX = tTargetRoomCoords.nSubtileX;
            nAABBWidth = tStartRoomCoords.nSubtileX + tStartRoomCoords.nSubtileWidth - tTargetRoomCoords.nSubtileX;
        }
        else
        {
            tPathRoomsAABB.nSubtileX = tStartRoomCoords.nSubtileX;
            nAABBWidth = tTargetRoomCoords.nSubtileX + tTargetRoomCoords.nSubtileWidth - tStartRoomCoords.nSubtileX;
        }
        tPathRoomsAABB.nSubtileWidth = nAABBWidth;
        if (tTargetRoomCoords.nSubtileY < tStartRoomCoords.nSubtileY)
        {
            tPathRoomsAABB.nSubtileY = tTargetRoomCoords.nSubtileY;
            nAABBHeight = tStartRoomCoords.nSubtileY + tStartRoomCoords.nSubtileHeight - tTargetRoomCoords.nSubtileY;
        }
        else
        {
            tPathRoomsAABB.nSubtileY = tStartRoomCoords.nSubtileY;
            nAABBHeight = tTargetRoomCoords.nSubtileY + tTargetRoomCoords.nSubtileHeight - tStartRoomCoords.nSubtileY;
        }
        tPathRoomsAABB.nSubtileHeight = nAABBHeight;
        if (nAABBWidth != tStartRoomCoords.nSubtileWidth)
        {
            goto height;
        }
        goto widen;
    }
    else
    {
        nAABBHeight = tPathRoomsAABB.nSubtileHeight;
        nAABBWidth = tPathRoomsAABB.nSubtileWidth;
widen:
        tPathRoomsAABB.nSubtileX -= 10;
        tPathRoomsAABB.nSubtileWidth = nAABBWidth + 20;
    }
height:
    if (nAABBHeight == tStartRoomCoords.nSubtileHeight)
    {
        nAABBHeight += 20;
        tPathRoomsAABB.nSubtileY -= 10;
        tPathRoomsAABB.nSubtileHeight = nAABBHeight;
    }
    return tPathRoomsAABB.PATH_IdaStar_ComputePathWithRooms(pPathInfo);
}

