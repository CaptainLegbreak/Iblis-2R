struct D2DrlgTileRegion { unsigned char pad0[0x28]; int nRegion; };
struct D2DrlgTileGrid { unsigned char pad0[0x18]; D2DrlgTileRegion** pCells; int* pRowOffsets; };
// 0x00000001403FA790
D2DrlgTileRegion* sub_00000001403FA790(D2DrlgTileGrid* pGrid, int nX, int nY)
{
    return pGrid->pCells[static_cast<long long>(pGrid->pRowOffsets[nY]) + nX];
}
