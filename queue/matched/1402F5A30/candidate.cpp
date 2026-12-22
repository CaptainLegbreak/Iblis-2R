// Non-original ordinary minimum-of-member-values reference boundary; both references live through the expression.
inline const int& Minimum(const int&a,const int&b){return a<b?a:b;}
extern "C" int abs(int);
#pragma intrinsic(abs)
// Full primary Outdoors795 with D2MOO's supplied complete biased-index table representation; all actual dataset-prefixed gameplay API slots retained.
using U64=unsigned long long;using S64=long long;
struct Grid{char p[8];int width,height,count;U64*cells;int*rows;};struct Vertex{int nPosX,nPosY;unsigned char nDirection;unsigned dwFlags;Vertex*pNext;};struct Outdoor{unsigned flags;Grid pGrid[4];int width,rooms,nGridWidth,nGridHeight;Vertex*pVertex;};struct Level{char p[0x18];Outdoor*pOutdoors;char q[0x1C0];int nLevelType;char r[0x14];int eLevelId;};
unsigned char DATATBLS_GetActFromLevel(unsigned char,int); // 0x00000001402593D0
void sub_00000001402F3BA0(unsigned char,Level*,int,int,int,int,bool); // 0x00000001402F3BA0
// iblis: differs complete primaryOutdoors146 SpawnOutdoorPresetEx and wholecurrent seven-slot calls prove dataset,Level,x,y,preset,picked,bool; older three-slot Owner callback declarations are partial opaque views, no callee implementation changed or inputs omitted.
int sub_00000001402F55F0(int,int,int,int,int); // 0x00000001402F55F0
void sub_00000001402F5690(Level*); // 0x00000001402F5690
void sub_0000000140301540(U64*,U64); // 0x0000000140301540
void sub_0000000140301580(U64*,U64); // 0x0000000140301580
inline U64* Cell(Grid*g,S64 x,S64 y){return &g->cells[S64(g->rows[y])+x];}
inline void Alter(Grid*g,int x,int y,U64 f,int op){if(op==5)sub_0000000140301580(Cell(g,x,y),f);else sub_0000000140301540(Cell(g,x,y),f);}
// Original table's logical anchor is its center; this complete 3x3 source prefix is addressed with +4, avoiding negative array-pointer arithmetic.
extern const int g_0000000141730570[9]={-1,1,-1,0,-1,2,-1,3,-1}; // 0x0000000141730570
// Real 12-row source object starts at old0630/current2580. D2MOO prepended an explicitly-invalid neighboring row; that unrelated prefix is excluded, never copied from image. Flat storage retains source row/style addressing.
extern const int g_0000000141642580[48]={0,4,364,799,16,5,365,800,17,6,366,801,0,7,367,802,18,8,368,803,19,9,369,804,22,10,370,805,0,11,371,806,0,12,372,807,23,13,373,808,0,14,374,809,0,15,375,810}; // 0x0000000141642580
extern const int g_0000000141642240[12][2]={{881,957},{882,958},{883,959},{884,960},{885,961},{886,962},{887,963},{888,964},{889,965},{890,966},{891,967},{892,968}}; // 0x0000000141642240
extern const int g_00000001417308F0[5][2]={{373,372},{372,375},{0,0},{373,374},{374,375}}; // 0x00000001417308F0
inline int DRLGOUTDOORS_GetBorderLevelPrestId(int x,int y,int style){int row=g_0000000141730570[S64(x)+3*S64(y)+4];if(style>=4)return g_0000000141642240[row][style-4];return g_0000000141642580[S64(row)*4+S64(style)];}
inline int DRLGOUTDOORS_GetBorderLookupId(Level* pLevel, bool bFlag)
{
    switch (pLevel->nLevelType)
    {
    case 2:
        return !bFlag;
    case 16:
        return 2;
    case 27:
        return 3;
    case 31:
        return ((pLevel->eLevelId == 117) + 4);
    }
    return -1;
}

inline void DRLGVER_GetCoordDiff(Vertex* pVertex, int* pDirectionX, int* pDirectionY)
{
    *pDirectionX = pVertex->pNext->nPosX - pVertex->nPosX;
    *pDirectionY = pVertex->pNext->nPosY - pVertex->nPosY;

    if (*pDirectionX < 0)
    {
        *pDirectionX = -1;
    }
    else if (*pDirectionX > 0)
    {
        *pDirectionX = 1;
    }

    if (*pDirectionY < 0)
    {
        *pDirectionY = -1;
    }
    else if (*pDirectionY > 0)
    {
        *pDirectionY = 1;
    }
}
// 0x00000001402F5A30
void sub_00000001402F5A30(unsigned char version,Level* pLevel)
{
    int nCurrentDiffX;
    int nCurrentDiffY;
    int nNextDiffX;
    int nNextDiffY;
    int nCurrentDiffXAbs;
    int nCurrentDiffYAbs;
    int nCurrentX;
    int nCurrentY;
    int nNextX;
    int nNextY;
    int nDelta;
    int nDiff;
    int nX;
    int nY;
    int nIndex;
    int nLevelPrestId;
    int nStyle;
    U64 nPacked; // Actual current grid-mask value, consumed by U64 OR. Only local values1/3.
    unsigned char nDirection;

    unsigned char nAct = DATATBLS_GetActFromLevel(version,pLevel->eLevelId);
    Outdoor* pOutdoors = pLevel->pOutdoors;
    Vertex* pVertex = pOutdoors->pVertex;
    Vertex* pNext = pVertex->pNext;

    do
    {
        DRLGVER_GetCoordDiff(pVertex, &nCurrentDiffX, &nCurrentDiffY);
        DRLGVER_GetCoordDiff(pNext, &nNextDiffX, &nNextDiffY);

        nCurrentDiffXAbs=abs(nCurrentDiffX);

        nCurrentDiffYAbs=abs(nCurrentDiffY);

        nCurrentX = pVertex->nPosX;
        nCurrentY = pVertex->nPosY;
        nNextX = pNext->nPosX;
        nNextY = pNext->nPosY;
        if (nCurrentDiffXAbs)
        {
            nDelta = nCurrentX - nNextX;
            nDiff=abs(nDelta);
        }
        else
        {
            nDelta = nCurrentY - nNextY;
            nDiff=abs(nDelta);
        }

        nDirection = pVertex->nDirection;
        nPacked = nDirection != 0 ? 3 : 1;

        nLevelPrestId = DRLGOUTDOORS_GetBorderLevelPrestId(nCurrentDiffX, nCurrentDiffY, DRLGOUTDOORS_GetBorderLookupId(pLevel, nDirection != 0));

        if (!(pVertex->dwFlags & 2))
        {
            while (nCurrentX != nNextX || nCurrentY != nNextY)
            {
                nCurrentX += nCurrentDiffX;
                nCurrentY += nCurrentDiffY;
                sub_00000001402F3BA0(version,pLevel, nCurrentX, nCurrentY, nLevelPrestId, -1, 0);
                Alter(&pOutdoors->pGrid[2], nCurrentX, nCurrentY, nPacked, 0);
            }
        }

        if (pVertex->dwFlags & 1 && !(pVertex->dwFlags & 2))
        {
            switch (nAct)
            {
            case 0:
            case 4:
                nX = Minimum(pVertex->nPosX,pNext->nPosX) + nCurrentDiffXAbs * nDiff / 2;

                nY = Minimum(pVertex->nPosY,pNext->nPosY) + nCurrentDiffYAbs * nDiff / 2;

                if (pLevel->eLevelId == 17)
                {
                    Alter(&pOutdoors->pGrid[2], nX, nY, 0xF0000, 5);
                    Alter(&pOutdoors->pGrid[2], nX, nY, 0x40400, 0);
                }
                else
                {
                    Alter(&pOutdoors->pGrid[2], nX, nY, 0xF0000, 5);
                    Alter(&pOutdoors->pGrid[2], nX, nY, 0x30400, 0);
                }
                break;

            case 3:
                nX = Minimum(pVertex->nPosX,pNext->nPosX) + nCurrentDiffXAbs * nDiff / 2;

                nY = Minimum(pVertex->nPosY,pNext->nPosY) + nCurrentDiffYAbs * nDiff / 2;

                Alter(&pOutdoors->pGrid[2], nX, nY, 0xF0000, 5);
                Alter(&pOutdoors->pGrid[2], nX, nY, 0x30400, 0);
                break;

            case 1:
                nX = Minimum(pVertex->nPosX,pNext->nPosX) + nCurrentDiffXAbs * nDiff / 2;

                nY = Minimum(pVertex->nPosY,pNext->nPosY) + nCurrentDiffYAbs * nDiff / 2;

                nIndex = nCurrentDiffX + 2 * nCurrentDiffY + 2;
                sub_00000001402F3BA0(version,pLevel, nX, nY, g_00000001417308F0[nIndex][0], -1, 0);
                sub_00000001402F3BA0(version,pLevel, nX + nCurrentDiffXAbs, nY + nCurrentDiffYAbs, g_00000001417308F0[nIndex][1], -1, 0);
                break;
            }
        }

        if (nDirection || (nDirection = pNext->nDirection) != 0)
        {
            nPacked |= 2;
        }

        nStyle = DRLGOUTDOORS_GetBorderLookupId(pLevel, nDirection != 0);

        if (pVertex->dwFlags & 2)
        {
            if (pNext->dwFlags & 2)
            {
                nLevelPrestId = sub_00000001402F55F0(nCurrentDiffX, nCurrentDiffY, nNextDiffX, nNextDiffY, nStyle);
            }
            else
            {
                nLevelPrestId = sub_00000001402F55F0(nCurrentDiffX, nCurrentDiffY, 2 * nNextDiffX, 2 * nNextDiffY, nStyle);
            }
        }
        else
        {
            if (pNext->dwFlags & 2)
            {
                nLevelPrestId = sub_00000001402F55F0(2 * nCurrentDiffX, 2 * nCurrentDiffY, nNextDiffX, nNextDiffY, nStyle);
            }
            else
            {
                nLevelPrestId = sub_00000001402F55F0(2 * nCurrentDiffX, 2 * nCurrentDiffY, 2 * nNextDiffX, 2 * nNextDiffY, nStyle);
            }
        }

        if (nLevelPrestId == 19)
        {
            if (pVertex->nDirection == 1)
            {
                if (pNext->nDirection != 1)
                {
                    nLevelPrestId = 20;
                }
                else
                {
                    nLevelPrestId = 19;
                }
            }
            else
            {
                nLevelPrestId = 21;
            }
        }

        if (nLevelPrestId != 0)
        {
            sub_00000001402F3BA0(version,pLevel, nNextX, nNextY, nLevelPrestId, -1, 0);
            Alter(&pOutdoors->pGrid[2], nNextX, nNextY, nPacked, 0);
        }

        pVertex = pNext;
        pNext = pNext->pNext;
    }
    while (pVertex != pOutdoors->pVertex);

    sub_00000001402F5690(pLevel);
}





