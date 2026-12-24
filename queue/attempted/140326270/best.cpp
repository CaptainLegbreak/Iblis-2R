// Full ordinary object populate primary source, source-anchored table141648180.
#include "D2Assert.h"
extern "C" void* memcpy(void*,const void*,unsigned long long);
extern "C" void* memset(void*,int,unsigned long long);
#pragma intrinsic(memcpy,memset)
struct D2SeedStrc{unsigned low,high;};
struct D2ObjectControlStrc{D2SeedStrc pSeed;};
struct D2GameStrc{char u0[0x106];unsigned char version;char u107[0x20C9];D2ObjectControlStrc*objects;};
struct D2UnitStrc;
struct D2CoordStrc{int nX,nY;};
struct D2DrlgCoordsStrc{int nSubtileX,nSubtileY,nSubtileWidth,nSubtileHeight,nTileX,nTileY,nTileWidth,nTileHeight;};
struct D2ActiveRoomStrc{char u0[0x80];D2DrlgCoordsStrc coords;};
struct D2ObjectsTxt{char u0[0x90];int dwSizeX,dwSizeY;char u98[0x8A];unsigned char nXSpacing,nYSpacing;char u124[0x44];};
D2ObjectsTxt* sub_0000000140254330(unsigned char,unsigned); // 0x0000000140254330
// iblis: differs D2ObjectsTxt is the same established full168-byte ObjectsRecord prefix, nativefields90/94/122/123.
D2UnitStrc* SUNIT_AllocUnitData(int,int,int,int,D2GameStrc*,D2ActiveRoomStrc*,short,int,int,void*); // 0x000000014032B170
// iblis: differs full current10args proven all three known ordinary source callers: real mode7 isshort, added trailing pointerNULL atstack48. Legacy9arg primary is olderbuild.
struct D2BoundingBoxStrc{int nLeft,nBottom,nRight,nTop;D2BoundingBoxStrc(){} // Non-original typed deferred scalarbox initialization, all fields assigned before use.
};
unsigned short sub_0000000140263540(D2ActiveRoomStrc*,D2BoundingBoxStrc*,unsigned); // 0x0000000140263540
unsigned short sub_0000000140263330(D2ActiveRoomStrc*,int,int,int); // 0x0000000140263330
// iblis: differs D2ActiveRoomStrc is same canonicalworldroom prefix as older Room_140263330 declaration.
int sub_0000000140324E80(D2ActiveRoomStrc*,D2DrlgCoordsStrc*,D2CoordStrc*,int,int); // 0x0000000140324E80
// iblis: differs actual Bounds_140324E80/Point_140324E80 are these same source roomcoords first4ints/point2ints; larger knownroomcoords prefix does not change pointerABI.
extern int gnObjectSpawnOffsetsX[8]; // 0x0000000141572030
extern int gnObjectSpawnOffsetsY[8]; // 0x0000000141572050
extern int gnCasket6ClusterIds[2]; // 0x0000000141901868
extern int gnCasketClusterIds[3]; // 0x00000001419017F0
extern int gnUrnClusterIds[5]; // 0x00000001418FF9F8
extern int gnMummyCoffinClusterIds[2]; // 0x00000001418FFA58
extern int gnBasketClusterIds[2]; // 0x00000001419018F0
// Source initializer lengths from full D2MOO Objects.cpp998; current retail inlines same counts.
constexpr int gnCasket6ClusterIdCount=2,gnCasketClusterIdCount=3,gnUrnClusterIdCount=5,gnMummyCoffinClusterIdCount=2,gnBasketClusterIdCount=2;
enum{OBJECT_CASKET5=1,OBJECT_CASKET6=3,OBJECT_URN1=4,OBJECT_BARREL=7,OBJECT_CRATE=46,OBJECT_CASKET3=79,OBJECT_MUMMY_COFFIN_LEFT=89,OBJECT_BASKET1=208,OBJECT_BASKET2=209};
inline D2ObjectControlStrc* OBJRGN_GetObjectControlFromGame(D2GameStrc*g,D2ActiveRoomStrc*){return g->objects;}
__forceinline void DUNGEON_GetRoomCoordinates(D2ActiveRoomStrc*r,D2DrlgCoordsStrc*c){if(!r){memset(c,0,sizeof(*c));return;}memcpy(c,&r->coords,sizeof(*c));}
__forceinline unsigned OBJECTS_RollSeed_Inline(D2SeedStrc*s){auto n=s->high+0x6AC690C5ull*s->low;s->low=(unsigned)n;s->high=(unsigned)(n>>32);return (unsigned)n;}
__forceinline unsigned OBJECTS_RollSeedHi_Inline(D2SeedStrc*s){auto n=s->high+0x6AC690C5ull*s->low;s->high=(unsigned)(n>>32);s->low=(unsigned)n;return (unsigned)n;}
__forceinline unsigned OBJECTS_RollLimited_Inline(D2SeedStrc*s,int max){if(max<=0)return 0;if((max-1)&max)return OBJECTS_RollSeed_Inline(s)%max;return OBJECTS_RollSeed_Inline(s)&(max-1);}
__forceinline unsigned OBJECTS_RollLimitedHi_Inline(D2SeedStrc*s,int max){if(max<=0)return 0;if((max-1)&max)return OBJECTS_RollSeedHi_Inline(s)%max;return OBJECTS_RollSeedHi_Inline(s)&(max-1);}
__forceinline unsigned RollLimited(D2SeedStrc*s,int max){return OBJECTS_RollLimited_Inline(s,max);}
__forceinline unsigned ITEMS_RollLimitedRandomNumber(D2SeedStrc*s,int max){return OBJECTS_RollLimited_Inline(s,max);}
__forceinline unsigned OBJECTS_RollObjectIndex_Inline(D2SeedStrc*s){return OBJECTS_RollLimitedHi_Inline(s,gnUrnClusterIdCount);}
__forceinline unsigned short Check(D2ActiveRoomStrc*r,int x,int y,unsigned sx,unsigned sy,unsigned mask){if((int)sx<=1&&(int)sy<=1)return sub_0000000140263330(r,x,y,mask);D2BoundingBoxStrc b;b.nLeft=x-(sx>>1);b.nRight=b.nLeft+sx-1;b.nBottom=y-(sy>>1);b.nTop=b.nBottom+sy-1;return sub_0000000140263540(r,&b,mask);}
__forceinline int OBJECTS_CanPlaceObject(D2DrlgCoordsStrc*c,D2CoordStrc*p,D2ActiveRoomStrc*r,int sx,int sy){if(c->nSubtileWidth<2||c->nSubtileHeight<2)return 0;if((unsigned short)p->nX>c->nSubtileX+2&&(unsigned short)p->nY>c->nSubtileY+2&&(unsigned short)p->nX<c->nSubtileWidth+c->nSubtileX-sx&&(unsigned short)p->nY<c->nSubtileHeight+c->nSubtileY-sy&&!Check(r,p->nX,p->nY,sx+2,sy+2,0x3F11))return 1;return 0;}
inline int OBJECTS_CanPlaceObjectWithClearance(D2ActiveRoomStrc*r,int sy,D2DrlgCoordsStrc*c,D2CoordStrc*p,int sx){return sub_0000000140324E80(r,c,p,sx,sy);}
// All RNG is ordinary noncryptographic game seed; no cryptographic/protection functionality.

// 0x0000000140326270
D2UnitStrc* sub_0000000140326270(D2GameStrc* pGame, D2ActiveRoomStrc* hRoom, unsigned char nDensity, int nObjectId, unsigned short nProbability)
{
    D2CoordStrc position;
    D2ObjectsTxt* pRecord = sub_0000000140254330(pGame->version,nObjectId);
    int nSizeX = pRecord->dwSizeX;
    int nSizeY = pRecord->dwSizeY;
    D2DrlgCoordsStrc roomCoords;
    DUNGEON_GetRoomCoordinates(hRoom, &roomCoords);
    D2ObjectControlStrc* pControl = OBJRGN_GetObjectControlFromGame(pGame, hRoom);
    if (OBJECTS_RollSeedHi_Inline(&pControl->pSeed) % 100 > nProbability) return 0;
    int nTries = 12;
    bool bSmall = false;
    int* pIds;
    int nRange, nBase;
    if (nObjectId == OBJECT_CASKET6) {
        pIds = gnCasket6ClusterIds; nObjectId = gnCasket6ClusterIdCount; nTries = 18; nRange = 5; nBase = 5;
    } else if (nObjectId == OBJECT_CASKET3 || nObjectId == OBJECT_CASKET5) {
        pIds = gnCasketClusterIds; nObjectId = gnCasketClusterIdCount; nRange = 5; nBase = 5;
    } else if (nObjectId == OBJECT_URN1) {
        pIds = gnUrnClusterIds; nObjectId = gnUrnClusterIdCount; nRange = 0; nBase = 1; bSmall = true;
    } else if (nObjectId == OBJECT_MUMMY_COFFIN_LEFT) {
        pIds = gnMummyCoffinClusterIds; nObjectId = gnMummyCoffinClusterIdCount; nRange = 5; nBase = 5;
    } else if (nObjectId == OBJECT_BASKET1 || nObjectId == OBJECT_BASKET2) {
        pIds = gnBasketClusterIds; nObjectId = gnBasketClusterIdCount; nRange = 0; nBase = 1; bSmall = true;
    } else return 0;
    int nClusters = ((roomCoords.nSubtileWidth * roomCoords.nSubtileHeight >> 7) * nDensity) >> 8;
    D2UnitStrc* pResult = 0;
    while (nClusters > 0) {
        if (nTries <= 0) break;
        int nClassId = pIds[RollLimited(&pControl->pSeed, nObjectId)];
        position.nX = roomCoords.nSubtileX + RollLimited(&pControl->pSeed, roomCoords.nSubtileWidth - nSizeX - 1);
        position.nY = roomCoords.nSubtileY + RollLimited(&pControl->pSeed, roomCoords.nSubtileHeight - nSizeY - 1);
        D2CoordStrc coord;
        coord.nX = position.nX; coord.nY = position.nY;
        if (OBJECTS_CanPlaceObjectWithClearance(hRoom, pRecord->dwSizeY, &roomCoords, &coord, pRecord->dwSizeX) == 1) {
            D2_ASSERT(hRoom);
            SUNIT_AllocUnitData(2, nClassId, position.nX, position.nY, pGame, hRoom, 1, 0, 0, nullptr);
            int nClusterTries = 1;
            int bSuccess = 1;
            pResult = 0;
            while (!RollLimited(&pControl->pSeed, nClusterTries >> 1) && bSuccess) {
                int i = 0;
                bSuccess = 0;
                int nLimit = 3 * (nClusters < 4 ? 4 : nClusters);
                while (!bSuccess) {
                    if (i >= nLimit) break;
                    nClassId = OBJECTS_RollSeedHi_Inline(&pControl->pSeed) & 7;
                    position.nX += 2 * gnObjectSpawnOffsetsX[nClassId] * (nBase + RollLimited(&pControl->pSeed, nRange));
                    position.nY += 2 * gnObjectSpawnOffsetsY[nClassId] * (nBase + RollLimited(&pControl->pSeed, nRange));
                    coord.nX = position.nX; coord.nY = position.nY;
                    if (bSmall) bSuccess = OBJECTS_CanPlaceObject(&roomCoords, &coord, hRoom, pRecord->dwSizeX, pRecord->dwSizeY);
                    else bSuccess = OBJECTS_CanPlaceObjectWithClearance(hRoom, pRecord->dwSizeY, &roomCoords, &coord, pRecord->dwSizeX);
                    ++i;

                }
                if (bSuccess) {
                    nClassId = pIds[RollLimited(&pControl->pSeed, nObjectId)];
                    pResult = SUNIT_AllocUnitData(2, nClassId, position.nX, position.nY, pGame, hRoom, 1, 0, 0, nullptr);
                    ++nClusterTries;
                }
            }
            --nClusters;
        }
        --nTries;
    }
    return pResult;
}
