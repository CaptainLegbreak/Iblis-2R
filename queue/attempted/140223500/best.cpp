// Complete primary Path.cpp2004 and exact unsigned nullable coordinate accessors220/232. All opaque velocity inputs retained.
struct Point {unsigned short X,Y;};struct Unit;
struct Coords {int nSubtileX,nSubtileY,nSubtileWidth,nSubtileHeight;};struct Room {char pad[0x80];Coords tCoords;};
struct D2DynamicPathStrc {struct{unsigned short fracX,wPosX,fracY,wPosY;}tGameCoords;char pad8[8];Point tTargetCoord;char pad14[0xc];Room*pRoom;char pad28[8];int dwCurrentPointIdx,dwPathPoints;char pad38[0x10];unsigned dwFlags;int nStepCounter;char pad50[0x20];Unit*hTarget;char pad78[0x50];Point PathPoints[78];};
struct StaticPath {char pad[0x10];unsigned x,y;};
struct Unit {unsigned type;char pad[0x34];union{StaticPath*stationary;D2DynamicPathStrc*dynamic;};};
inline unsigned PATH_InlineGetUnitX(Unit*u){switch(u->type){case 2:case 4:case 5:return u->stationary->x;}return u->dynamic?u->dynamic->tGameCoords.wPosX:0;}
inline unsigned PATH_InlineGetUnitY(Unit*u){switch(u->type){case 2:case 4:case 5:return u->stationary->y;}return u->dynamic?u->dynamic->tGameCoords.wPosY:0;}
int sub_0000000140244E60(D2DynamicPathStrc*,int,int); // 0x0000000140244E60
// 0x0000000140223500
int sub_0000000140223500(D2DynamicPathStrc* pPath)
{
    Point tOldCoords;
    tOldCoords.X = pPath->tGameCoords.wPosX;
    tOldCoords.Y = pPath->tGameCoords.wPosY;

    pPath->dwCurrentPointIdx = 0;

    if (pPath->hTarget)
    {
        pPath->tTargetCoord.X = PATH_InlineGetUnitX(pPath->hTarget);
        pPath->tTargetCoord.Y = PATH_InlineGetUnitY(pPath->hTarget);
    }

    int nXDistance = tOldCoords.X - pPath->tTargetCoord.X;
    if (nXDistance < 0)
    {
        nXDistance = -nXDistance;
    }
    if (nXDistance >= 100)
    {
        return 0;
    }

    int nYDistance = tOldCoords.Y - pPath->tTargetCoord.Y;
    if (nYDistance < 0)
    {
        nYDistance = -nYDistance;
    }
    if (nYDistance >= 100)
    {
        return 0;
    }

    if (!pPath->tTargetCoord.X || !pPath->tTargetCoord.Y)
    {
        return 0;
    }

    pPath->PathPoints[0] = pPath->tTargetCoord;
    pPath->dwPathPoints = 1;
    pPath->nStepCounter = 0;
    sub_0000000140244E60(pPath, 1, 1);

    Room* pRoom = pPath->pRoom;
    if (!pRoom
        || !(pPath->tTargetCoord.X >= pRoom->tCoords.nSubtileX && pPath->tTargetCoord.X < pRoom->tCoords.nSubtileX + pRoom->tCoords.nSubtileWidth
            && pPath->tTargetCoord.Y >= pRoom->tCoords.nSubtileY && pPath->tTargetCoord.Y < pRoom->tCoords.nSubtileY + pRoom->tCoords.nSubtileHeight))
    {
        pPath->dwFlags |= 1;
    }
    return pPath->dwPathPoints;
}

