struct D2PathPointStrc
{
    unsigned short X;
    unsigned short Y;
};

// Writes the points of a Bresenham line from tStartPoint (excluded) to tTargetPoint into pOutPoints, from nIndex on,
// and "null terminates" the list by setting the next point's X to 0. Returns the index of the terminator.
// 0x00000001402FCBF0
int sub_00000001402FCBF0_BresenhamLine(D2PathPointStrc tStartPoint, D2PathPointStrc tTargetPoint, D2PathPointStrc* pOutPoints, int nDistMax, int* pMajorDirection, int nIndex)
{
const int nMaxManhattanDistMinusOne = nDistMax - 1;
*pMajorDirection = 0;

int nAbsDiffX = tTargetPoint.X - tStartPoint.X;
int nAbsDiffY = tTargetPoint.Y - tStartPoint.Y;
int nStepX = 1;
int nStepY = 1;
if (nAbsDiffX < 0)
{
nAbsDiffX = -nAbsDiffX;
nStepX = -1;
}
if (nAbsDiffY < 0)
{
nAbsDiffY = -nAbsDiffY;
nStepY = -1;
}

int nbPoints = nIndex;
if (nAbsDiffX == 0)
{
if (nAbsDiffY > 0)
{
*pMajorDirection = nStepY > 0 ? 2 : 0;
if (nAbsDiffY > nMaxManhattanDistMinusOne)
{
pOutPoints[nIndex].X = 0;
return nIndex;
}

unsigned short nY = tStartPoint.Y;
while (nAbsDiffY--)
{
nY += nStepY;
pOutPoints[nbPoints].X = tStartPoint.X;
pOutPoints[nbPoints].Y = nY;
++nbPoints;
}

}
}
else if (nAbsDiffY == 0)
{
*pMajorDirection = nStepX > 0 ? 1 : 3;
if (nAbsDiffX > nMaxManhattanDistMinusOne)
{
pOutPoints[nIndex].X = 0;
return nIndex;
}

unsigned short nX = tStartPoint.X;
while (nAbsDiffX--)
{
nX += nStepX;
pOutPoints[nbPoints].X = nX;
pOutPoints[nbPoints].Y = tStartPoint.Y;
++nbPoints;
}

}
else if (nAbsDiffX >= nAbsDiffY)
{
*pMajorDirection = nStepX > 0 ? 1 : 3;
if (nAbsDiffX > nMaxManhattanDistMinusOne)
{
pOutPoints[nIndex].X = 0;
return nIndex;
}

unsigned short nX = tStartPoint.X;
unsigned short nY = tStartPoint.Y;
int nDeviation = 0;
const int nMajor = nAbsDiffX;
do
{
nX += nStepX;
nDeviation += nAbsDiffY;
if (nDeviation >= nMajor)
{
nDeviation -= nMajor;
nY += nStepY;
}
pOutPoints[nbPoints].X = nX;
pOutPoints[nbPoints].Y = nY;
++nbPoints;
}
while (--nAbsDiffX);

}
else
{
*pMajorDirection = nStepY > 0 ? 2 : 0;
if (nAbsDiffY > nMaxManhattanDistMinusOne)
{
pOutPoints[nIndex].X = 0;
return nIndex;
}

unsigned short nX = tStartPoint.X;
unsigned short nY = tStartPoint.Y;
int nDeviation = 0;
const int nMajor = nAbsDiffY;
do
{
nY += nStepY;
nDeviation += nAbsDiffX;
if (nDeviation >= nMajor)
{
nDeviation -= nMajor;
nX += nStepX;
}
pOutPoints[nbPoints].X = nX;
pOutPoints[nbPoints].Y = nY;
++nbPoints;
}
while (--nAbsDiffY);

}

end:
pOutPoints[nbPoints].X = 0;
return nbPoints;
}
