// New actual full64 game Random helper family validated by exactFlies371E30; caller explicitly narrows low32 for modulo.
// Full ordinary object populate primary source, source-anchored table141648180.
#include "D2Assert.h"
extern "C" void* memcpy(void*,const void*,unsigned long long);
extern "C" void* memset(void*,int,unsigned long long);
#pragma intrinsic(memcpy,memset)
struct D2SeedStrc{union{struct{unsigned low,high;};unsigned long long value;};};
struct D2ObjectControlStrc{D2SeedStrc pSeed;};
struct D2GameStrc{char u0[0x106];unsigned char version;char u107[0x20C9];D2ObjectControlStrc*objects;};
struct D2UnitStrc;
struct D2CoordStrc{int nX,nY;};
struct D2DrlgCoordsStrc{int nSubtileX,nSubtileY,nSubtileWidth,nSubtileHeight,nTileX,nTileY,nTileWidth,nTileHeight;};
struct D2ActiveRoomStrc{char u0[0x80];D2DrlgCoordsStrc coords;};
struct D2ObjectsTxt{char u0[0x90];int dwSizeX,dwSizeY;char u98[0x8A];unsigned char nXSpacing,nYSpacing;char u124[0x44];};
D2ObjectsTxt* sub_0000000140254330(unsigned char,unsigned); // 0x0000000140254330
// iblis: differs D2ObjectsTxt is the same established full168-byte ObjectsRecord prefix, nativefields90/94/122/123.
D2UnitStrc* SUNIT_AllocUnitData(int,int,int,int,D2GameStrc*,D2ActiveRoomStrc*,unsigned short,int,int,void*); // 0x000000014032B170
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
__forceinline unsigned long long OBJECTS_RollSeed_Inline(D2SeedStrc*s){auto n=s->high+0x6AC690C5ull*s->low;s->low=(unsigned)n;s->high=(unsigned)(n>>32);return n;}
__forceinline unsigned long long OBJECTS_RollSeedHi_Inline(D2SeedStrc*s){auto n=s->high+0x6AC690C5ull*s->low;s->high=(unsigned)(n>>32);s->low=(unsigned)n;return n;}
__forceinline unsigned OBJECTS_RollLimited_Inline(D2SeedStrc*s,int max){if(max<=0)return 0;if((max-1)&max)return (unsigned)OBJECTS_RollSeed_Inline(s)%max;return OBJECTS_RollSeed_Inline(s)&(max-1);}
__forceinline unsigned OBJECTS_RollLimitedHi_Inline(D2SeedStrc*s,int max){if(max<=0)return 0;if((max-1)&max)return (unsigned)OBJECTS_RollSeedHi_Inline(s)%max;return OBJECTS_RollSeedHi_Inline(s)&(max-1);}
__forceinline unsigned RollLimited(D2SeedStrc*s,int max){return OBJECTS_RollLimited_Inline(s,max);}
__forceinline unsigned ITEMS_RollLimitedRandomNumber(D2SeedStrc*s,int max){return OBJECTS_RollLimited_Inline(s,max);}
__forceinline unsigned OBJECTS_RollObjectIndex_Inline(D2SeedStrc*s){return OBJECTS_RollLimitedHi_Inline(s,gnUrnClusterIdCount);}
__forceinline unsigned short Check(D2ActiveRoomStrc*r,int x,int y,unsigned sx,unsigned sy,unsigned mask){if((int)sx<=1&&(int)sy<=1)return sub_0000000140263330(r,x,y,mask);D2BoundingBoxStrc b;b.nLeft=x-(sx>>1);b.nRight=b.nLeft+sx-1;b.nBottom=y-(sy>>1);b.nTop=b.nBottom+sy-1;return sub_0000000140263540(r,&b,mask);}
__forceinline int OBJECTS_CanPlaceObject(D2DrlgCoordsStrc*c,D2CoordStrc*p,D2ActiveRoomStrc*r,int sx,int sy){if(c->nSubtileWidth<2||c->nSubtileHeight<2)return 0;if((unsigned short)p->nX>c->nSubtileX+2&&(unsigned short)p->nY>c->nSubtileY+2&&(unsigned short)p->nX<c->nSubtileWidth+c->nSubtileX-sx&&(unsigned short)p->nY<c->nSubtileHeight+c->nSubtileY-sy&&!Check(r,p->nX,p->nY,sx+2,sy+2,0x3F11))return 1;return 0;}
inline int OBJECTS_CanPlaceObjectWithClearance(D2ActiveRoomStrc*r,int sy,D2DrlgCoordsStrc*c,D2CoordStrc*p,int sx){return sub_0000000140324E80(r,c,p,sx,sy);}
// All RNG is ordinary noncryptographic game seed; no cryptographic/protection functionality.

// 0x00000001403280D0
D2UnitStrc* sub_00000001403280D0(D2GameStrc* pGame, D2ActiveRoomStrc* hRoom, unsigned char bDensity, unsigned int nObjectId, unsigned short nProbability)
{
    D2ObjectsTxt* pObjectsTxt = sub_0000000140254330(pGame->version,nObjectId);
    D2_ASSERT(bDensity <= 128);
    D2ObjectControlStrc* pControl = OBJRGN_GetObjectControlFromGame(pGame, hRoom);
    D2SeedStrc* pSeed = &pControl->pSeed;
    if ((unsigned int)OBJECTS_RollSeedHi_Inline(pSeed) % 100 > nProbability) return 0;
    int nCount = 0;
    D2DrlgCoordsStrc bounds;
    DUNGEON_GetRoomCoordinates(hRoom, &bounds);
    int nClusters = ((bounds.nSubtileWidth * bounds.nSubtileHeight >> 7) * bDensity) >> 8;
    int nTries = 2 * nClusters;
    D2UnitStrc* pObject = 0;
    if (nClusters > 0)
    {
        int nLimit = 4 * nClusters;
        int bDone = 0;
        while (!bDone)
        {
            if (nTries <= 0)
                break;
        int nClassId = nObjectId;
        if (nObjectId != OBJECT_CRATE)
            nClassId = gnUrnClusterIds[OBJECTS_RollObjectIndex_Inline(pSeed)];
        D2CoordStrc base;
        base.nX = bounds.nSubtileX + OBJECTS_RollLimitedHi_Inline(pSeed, bounds.nSubtileWidth);
        base.nY = bounds.nSubtileY + OBJECTS_RollLimitedHi_Inline(pSeed, bounds.nSubtileHeight);
        D2CoordStrc coord;
        coord.nX = base.nX;
        coord.nY = base.nY;
        if (OBJECTS_CanPlaceObject(&bounds, &coord, hRoom, pObjectsTxt->dwSizeX, pObjectsTxt->dwSizeY) == 1)
        {
            if (nClassId != 46)
                nClassId = gnUrnClusterIds[ITEMS_RollLimitedRandomNumber(pSeed, gnUrnClusterIdCount)];
            D2_ASSERT(hRoom);
            SUNIT_AllocUnitData(2, nClassId, base.nX, base.nY, pGame, hRoom, 1, 0, 0, nullptr);
            int nClusterSize = 1;
            int bCanPlace = 1;
            pObject = 0;
            while (!OBJECTS_RollLimitedHi_Inline(pSeed, nClusterSize >> 1) && bCanPlace)
            {
                int i = 0;
                bCanPlace = 0;
                int nMax = 4;
                if (nLimit >= 4) nMax = nLimit;
                while (!bCanPlace)
                {
                    if (i >= nMax) break;
                    const unsigned int nDirection = (unsigned int)OBJECTS_RollSeedHi_Inline(pSeed) & 7;
                    base.nX += pObjectsTxt->nXSpacing * gnObjectSpawnOffsetsX[nDirection];
                    base.nY += pObjectsTxt->nYSpacing * gnObjectSpawnOffsetsY[nDirection];
                    coord.nX = base.nX;
                    coord.nY = base.nY;
                    bCanPlace = OBJECTS_CanPlaceObject(&bounds, &coord, hRoom, pObjectsTxt->dwSizeX, pObjectsTxt->dwSizeY);
                    ++i;
                }
                if (!bCanPlace) continue;
                pObject = SUNIT_AllocUnitData(2, nClassId, base.nX, base.nY, pGame, hRoom, 1, 0, 0, nullptr);
                if (pObject)
                {
                    ++nCount;
                    if (nCount >= 8) return pObject;
                }
                ++nClusterSize;
            }
            --nClusters;
            nLimit -= 4;
        }
            --nTries;
            if (nClusters <= 0)
                bDone = 1;
        }
    }
    return pObject;
}
