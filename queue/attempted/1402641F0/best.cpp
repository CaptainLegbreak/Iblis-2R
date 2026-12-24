// Full primary PATH_RayTrace PathMisc707; modern seven physical fields positively proved by complete PATH_Knockback_Server and current caller flow.
extern "C" int abs(int);
#pragma intrinsic(abs)
// Non-original selected volatile local-current-coordinate view preserves the actual local word publications across collision calls; external inputs/outputs unchanged.
struct D2PathPointStrc{unsigned short X,Y;D2PathPointStrc& operator=(const volatile D2PathPointStrc& o){X=o.X;Y=o.Y;return *this;}};
struct Room_140263330;
int sub_0000000140264150(Room_140263330*,int,int,int,int); // 0x0000000140264150
// Non-original standard abs spelling of bounded coordinate differences (same approach already exact Straight270).
// 0x00000001402641F0
int sub_00000001402641F0(Room_140263330* pRoom,int startX,int startY,unsigned short* pEndX,unsigned short* pEndY,int nCollisionPattern,int nCollisionMask){
// iblis: differs existing caller int inputs: physical coordinates are truncated to uint16 immediately, as primary point fields and every current incoming use prove. All seven live inputs retained.
D2PathPointStrc tStartCoord={(unsigned short)startX,(unsigned short)startY};

    const D2PathPointStrc tTargetPoint = {*pEndX,*pEndY};

    D2PathPointStrc tLastPointWithoutCollision = tStartCoord;
    volatile D2PathPointStrc tCurPoint = tStartCoord;
    const int nDeltaX = tTargetPoint.X - tStartCoord.X;
    const int nDeltaY = tTargetPoint.Y - tStartCoord.Y;
    const int nPointsX = abs(nDeltaX) + 1;
    const int nPointsY = abs(nDeltaY) + 1;
    int nXIncrement;
    int nYIncrement;

    if (nPointsX > nPointsY)
    {
        if (nDeltaX == 0)
        {
            nYIncrement = nDeltaY >= 0 ? 1 : -1;
            while (tLastPointWithoutCollision.Y != tTargetPoint.Y)
            {
                tCurPoint.Y += nYIncrement;
                if (sub_0000000140264150(pRoom, tStartCoord.X, tCurPoint.Y, nCollisionPattern, nCollisionMask))
                {
                    *pEndX = tLastPointWithoutCollision.X;
                    *pEndY = tLastPointWithoutCollision.Y;
                    return 0;
                }
                tLastPointWithoutCollision = tCurPoint;
            }
            return 1;
        }
        else
        {
            nXIncrement = nDeltaX >= 0 ? 1 : -1;
            nYIncrement = nDeltaY >= 0 ? 1 : -1;
            int nYOffset = nPointsY;
            while (tLastPointWithoutCollision.X != tTargetPoint.X)
            {
                tCurPoint.X += nXIncrement;
                if (sub_0000000140264150(pRoom, tCurPoint.X, tCurPoint.Y, nCollisionPattern, nCollisionMask))
                {
                    *pEndX = tLastPointWithoutCollision.X;
                    *pEndY = tLastPointWithoutCollision.Y;
                    return 0;
                }
                nYOffset += nPointsY;
                if (nYOffset >= nPointsX)
                {
                    nYOffset -= nPointsX;
                    tCurPoint.Y += nYIncrement;
                    if (nYOffset > 0)
                    {
                        if (sub_0000000140264150(pRoom, tCurPoint.X, tCurPoint.Y, nCollisionPattern, nCollisionMask))
                        {
                            *pEndX = tLastPointWithoutCollision.X;
                    *pEndY = tLastPointWithoutCollision.Y;
                            return 0;
                        }
                    }
                }
                tLastPointWithoutCollision = tCurPoint;
            }
            return 1;
        }
    }

    if (nPointsX < nPointsY)
    {
        if (nDeltaY == 0)
        {
            nXIncrement = nDeltaX >= 0 ? 1 : -1;
            while (tLastPointWithoutCollision.X != tTargetPoint.X)
            {
                tCurPoint.X += nXIncrement;
                if (sub_0000000140264150(pRoom, tCurPoint.X, tStartCoord.Y, nCollisionPattern, nCollisionMask))
                {
                    *pEndX = tLastPointWithoutCollision.X;
                    *pEndY = tLastPointWithoutCollision.Y;
                    return 0;
                }
                tLastPointWithoutCollision = tCurPoint;
            }
            return 1;
        }
        else
        {
            nXIncrement = nDeltaX >= 0 ? 1 : -1;
            nYIncrement = nDeltaY >= 0 ? 1 : -1;
            int nEndOffsetX = nPointsX;
            while (tLastPointWithoutCollision.Y != tTargetPoint.Y)
            {
                tCurPoint.Y += nYIncrement;
                if (sub_0000000140264150(pRoom, tCurPoint.X, tCurPoint.Y, nCollisionPattern, nCollisionMask))
                {
                    *pEndX = tLastPointWithoutCollision.X;
                    *pEndY = tLastPointWithoutCollision.Y;
                    return 0;
                }
                nEndOffsetX += nPointsX;
                if (nEndOffsetX >= nPointsY)
                {
                    nEndOffsetX -= nPointsY;
                    tCurPoint.X += nXIncrement;
                    if (nEndOffsetX > 0)
                    {
                        if (sub_0000000140264150(pRoom, tCurPoint.X, tCurPoint.Y, nCollisionPattern, nCollisionMask))
                        {
                            *pEndX = tLastPointWithoutCollision.X;
                    *pEndY = tLastPointWithoutCollision.Y;
                            return 0;
                        }
                    }
                }
                tLastPointWithoutCollision = tCurPoint;
            }
            return 1;
        }
    }

    nXIncrement = nDeltaX >= 0 ? 1 : -1;
    nYIncrement = nDeltaY >= 0 ? 1 : -1;
    while (tLastPointWithoutCollision.X != tTargetPoint.X)
    {
        tCurPoint.X += nXIncrement;
        tCurPoint.Y += nYIncrement;
        if (sub_0000000140264150(pRoom, tCurPoint.X, tCurPoint.Y, nCollisionPattern, nCollisionMask))
        {
            *pEndX = tLastPointWithoutCollision.X;
                    *pEndY = tLastPointWithoutCollision.Y;
            return 0;
        }
        tLastPointWithoutCollision = tCurPoint;
    }
    return 1;

}

