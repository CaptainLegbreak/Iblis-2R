// True when the tile at (nX, nY) of the grid at +0x58 of the object at +0x18 does not have flag bit 10.

struct D2DrlgTileGrid;

struct sub_00000001403EE0B0_TileFlags
{
    unsigned long long nUnknown : 10;
    unsigned long long bFlag10 : 1;
};

struct sub_00000001403EE0B0_Level
{
    char _unk0x00[0x58];
    char tTileGrid[0x8];                             // +0x58 (D2DrlgTileGrid)
};

struct sub_00000001403EE0B0_Owner
{
    char _unk0x00[0x18];
    sub_00000001403EE0B0_Level* pLevel;              // +0x18
};

sub_00000001403EE0B0_TileFlags sub_00000001403FA790(D2DrlgTileGrid* pGrid, int nX, int nY);   // 0x00000001403FA790
// iblis: differs the caller tests bit 10 of the returned rax (shr rax,0xa; not al; and al,1): an 8-byte value, not a pointer

// 0x00000001403EE0B0
bool sub_00000001403EE0B0(sub_00000001403EE0B0_Owner* pOwner, int nX, int nY)
{
    return !sub_00000001403FA790((D2DrlgTileGrid*)pOwner->pLevel->tTileGrid, nX, nY).bFlag10;
}
