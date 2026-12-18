// True when the tile at (nX, nY) of the grid at +0x58 of the object at +0x18 has none of the flags 0x1B81.

struct D2DrlgTileGrid;

struct sub_00000001403EE200_TileFlags
{
    unsigned long long nFlags;                       // +0x00
};

struct sub_00000001403EE200_Level
{
    char _unk0x00[0x58];
    char tTileGrid[0x8];                             // +0x58 (D2DrlgTileGrid)
};

struct sub_00000001403EE200_Owner
{
    char _unk0x00[0x18];
    sub_00000001403EE200_Level* pLevel;              // +0x18
};

sub_00000001403EE200_TileFlags sub_00000001403FA790(D2DrlgTileGrid* pGrid, int nX, int nY);   // 0x00000001403FA790
// iblis: differs the caller tests flag bits of the returned rax (test rax,0x1B81): an 8-byte value, not a pointer

// 0x00000001403EE200
bool sub_00000001403EE200(sub_00000001403EE200_Owner* pOwner, int nX, int nY)
{
    return (sub_00000001403FA790((D2DrlgTileGrid*)pOwner->pLevel->tTileGrid, nX, nY).nFlags & 0x1B81) == 0;
}
