// Complete primary DrlgGrid230, current OR/includeNext specialization proven by full source-known SetOutGridLinkFlags caller. ALL3 actual slots retained.
using U64 = unsigned long long;
using S64 = long long;
struct Grid_140301710
{
    char p[8];
    int width, height, count;
    U64* cells;
    int* rows;
};
struct Vertex
{
    int nPosX, nPosY;
    unsigned char direction;
    unsigned flags;
    Vertex* pNext;
};
void sub_0000000140301540(U64*, U64); // 0x0000000140301540
// Actual signed coordinates promoted separately to pointer indices, preserving the signed row value rather than zero-extending it.
inline U64* CellFlagsPointer(Grid_140301710* g, S64 x, S64 y)
{
    return &g->cells[S64(g->rows[y]) + x];
}
inline void Alter(Grid_140301710* g, S64 x, S64 y, U64 flag)
{
    sub_0000000140301540(CellFlagsPointer(g, x, y), flag);
}
// 0x0000000140301710
void sub_0000000140301710(Grid_140301710* pGrid, Vertex* pVertex, U64 nFlag)
{
    Vertex* pNext = pVertex->pNext;

    if (pVertex->nPosX == pNext->nPosX && pVertex->nPosY == pNext->nPosY)
    {
        Alter(pGrid, pVertex->nPosX, pVertex->nPosY, nFlag);
        return;
    }

    int nX;
    int nY;
    int nEndX;
    int nEndY;
    bool bHorizontal; // Local truth-value only, assigned exclusively false/true.

    if (pVertex->nPosX == pNext->nPosX)
    {
        nX = pVertex->nPosX;
        nEndX = pVertex->nPosX;
        bHorizontal = false;
        if (pVertex->nPosY < pNext->nPosY)
        {
            nY = pVertex->nPosY;
            nEndY = pNext->nPosY;
        }
        else
        {
            nY = pNext->nPosY;
            nEndY = pVertex->nPosY;
        }
    }
    else
    {
        bHorizontal = true;
        nY = pVertex->nPosY;
        nEndY = pVertex->nPosY;
        if (pVertex->nPosX < pNext->nPosX)
        {
            nX = pVertex->nPosX;
            nEndX = pNext->nPosX;
        }
        else
        {
            nX = pNext->nPosX;
            nEndX = pVertex->nPosX;
        }
    }

    if (bHorizontal)
    {
        ++nX;
    }
    else
    {
        ++nY;
    }

    while (nX != nEndX || nY != nEndY)
    {
        Alter(pGrid, nX, nY, nFlag);
        if (bHorizontal)
        {
            ++nX;
        }
        else
        {
            ++nY;
        }
    }
    // non-original: a lambda around the code; the original probably inlined a helper here
    [=]() -> void
    {

    Alter(pGrid, pVertex->nPosX, pVertex->nPosY, nFlag);
    {
        Alter(pGrid, pVertex->pNext->nPosX, pVertex->pNext->nPosY, nFlag);
    }
    }();
}
