// Complete primary DrlgGrid230, current OR/includeNext specialization proven by full source-known SetOutGridLinkFlags caller. ALL3 actual slots retained.
using U64 = unsigned long long;
using S64 = long long;
struct Grid_1402B8B20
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
void sub_00000001402B8950(U64*, U64); // 0x00000001402B8950
// Actual signed coordinates promoted separately to pointer indices, preserving the signed row value rather than zero-extending it.
inline U64* CellFlagsPointer(Grid_1402B8B20* g, S64 x, S64 y)
{
    return &g->cells[S64(g->rows[y]) + x];
}
inline void Alter(Grid_1402B8B20* g, S64 x, S64 y, U64 flag)
{
    sub_00000001402B8950(CellFlagsPointer(g, x, y), flag);
}
// 0x00000001402B8B20
void sub_00000001402B8B20(Grid_1402B8B20* pGrid, Vertex* pVertex, U64 nFlag)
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
