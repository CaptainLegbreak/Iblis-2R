#include "D2Assert.h"
// Complete primary PATH_PreparePathTargetForPathUpdate Path.cpp308; positively identified in full source-known CalcPath at collision flag1000 branch+340.
struct D2PathPointStrc{unsigned short X,Y;};struct Unit{unsigned dwUnitType;};struct Room_140263330;
struct D2DynamicPathStrc{char gap[0x40];Unit*pUnit;unsigned dwFlags;};
struct D2PathInfoStrc{D2PathPointStrc tStartCoord,tTargetCoord;Room_140263330*pStartRoom;char gap10[0x20];int nCollisionPattern,nCollisionMask;D2DynamicPathStrc*pDynamicPath;};
struct Coord{int nX,nY;};
extern const Coord gaDirectionToOffset[8]; // 0x000000014156E050
struct Directions{unsigned char first,second,third;};
extern const Directions g_000000014156FBA0[25]; // 0x000000014156FBA0
int sub_000000014028BAC0(D2PathPointStrc,D2PathPointStrc); // 0x000000014028BAC0
int sub_0000000140264150(Room_140263330*,int,int,int,int); // 0x0000000140264150
void sub_0000000140223650(D2PathInfoStrc*); // 0x0000000140223650
// Actual full PathUtil254 AltDirectionTriplet source, current table entries are bytes instead of classicDWORD.
inline void PATH_GetAltDirectionTriplet(int*out,D2PathPointStrc a,D2PathPointStrc b){int n=sub_000000014028BAC0(a,b);out[0]=g_000000014156FBA0[n].first;out[1]=g_000000014156FBA0[n].second;out[2]=g_000000014156FBA0[n].third;}
// 0x0000000140223750
int sub_0000000140223750(D2PathInfoStrc*pPathInfo){

    D2DynamicPathStrc* ptPath = pPathInfo->pDynamicPath;
    D2_ASSERT(!(ptPath->dwFlags & 0x40000));

    const unsigned short nStartX = pPathInfo->tStartCoord.X;
    const unsigned short nStartY = pPathInfo->tStartCoord.Y;
    const unsigned short nTargetX = pPathInfo->tTargetCoord.X;
    const unsigned short nTargetY = pPathInfo->tTargetCoord.Y;
    Room_140263330* pRoom = pPathInfo->pStartRoom;
    const int nCollisionPattern = pPathInfo->nCollisionPattern;
    const int nCollisionMask = pPathInfo->nCollisionMask;
    const int nUnitType = !ptPath->pUnit ? 6 : ptPath->pUnit->dwUnitType;

    D2PathPointStrc aTestDirPathPoints[3];
    aTestDirPathPoints[0].X = nTargetX;
    aTestDirPathPoints[0].Y = nTargetY;
    aTestDirPathPoints[1].X = nTargetX;
    aTestDirPathPoints[1].Y = nTargetY;
    aTestDirPathPoints[2].X = nTargetX;
    aTestDirPathPoints[2].Y = nTargetY;

    int aTestDir[3];
    PATH_GetAltDirectionTriplet(aTestDir, pPathInfo->tTargetCoord, pPathInfo->tStartCoord);
    while (1)
    {
        if (nStartX == aTestDirPathPoints[0].X && nStartY == aTestDirPathPoints[0].Y)
        {
            break;
        }

        aTestDirPathPoints[0].X += gaDirectionToOffset[aTestDir[0]].nX;
        aTestDirPathPoints[0].Y += gaDirectionToOffset[aTestDir[0]].nY;
        if (!sub_0000000140264150(pRoom, aTestDirPathPoints[0].X, aTestDirPathPoints[0].Y, nCollisionPattern, nCollisionMask))
        {
            pPathInfo->tTargetCoord.X = aTestDirPathPoints[0].X;
            pPathInfo->tTargetCoord.Y = aTestDirPathPoints[0].Y;
            if (aTestDirPathPoints[0].X == nStartX && aTestDirPathPoints[0].Y == nStartY)
            {
                return 0;
            }

            if (nUnitType == 0)
            {
                sub_0000000140223650(pPathInfo);
            }
            return 1;
        }

        aTestDirPathPoints[1].X += gaDirectionToOffset[aTestDir[1]].nX;
        aTestDirPathPoints[1].Y += gaDirectionToOffset[aTestDir[1]].nY;
        if (!sub_0000000140264150(pRoom, aTestDirPathPoints[1].X, aTestDirPathPoints[1].Y, nCollisionPattern, nCollisionMask))
        {
            pPathInfo->tTargetCoord.X = aTestDirPathPoints[1].X;
            pPathInfo->tTargetCoord.Y = aTestDirPathPoints[1].Y;
            if (aTestDirPathPoints[1].X == nStartX && aTestDirPathPoints[1].Y == nStartY)
            {
                return 0;
            }

            if (nUnitType == 0)
            {
                sub_0000000140223650(pPathInfo);
            }
            return 1;
        }

        if (aTestDir[2] != 0xFF)
        {
            aTestDirPathPoints[2].X += gaDirectionToOffset[aTestDir[2]].nX;
            aTestDirPathPoints[2].Y += gaDirectionToOffset[aTestDir[2]].nY;
            if (!sub_0000000140264150(pRoom, aTestDirPathPoints[2].X, aTestDirPathPoints[2].Y, nCollisionPattern, nCollisionMask))
            {
                pPathInfo->tTargetCoord.X = aTestDirPathPoints[2].X;
                pPathInfo->tTargetCoord.Y = aTestDirPathPoints[2].Y;
                if (aTestDirPathPoints[2].X == nStartX && aTestDirPathPoints[2].Y == nStartY)
                {
                    return 0;
                }

                if (nUnitType == 0)
                {
                    sub_0000000140223650(pPathInfo);
                }
                return 1;
            }
        }

        int aNextTestDir[3];
        PATH_GetAltDirectionTriplet(aNextTestDir, aTestDirPathPoints[0], pPathInfo->tStartCoord);
        aTestDir[0] = aNextTestDir[0];
    }

    return 0;

}

