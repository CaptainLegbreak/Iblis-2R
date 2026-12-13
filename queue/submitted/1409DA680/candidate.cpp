struct sub_00000001409DA680_Position
{
    int nX;                                         // 0x00
    int nY;                                         // 0x04
};

struct sub_00000001409DA680_Unit
{
    char pad0x000[0x148];
    int nX;                                         // 0x148
    int nY;                                         // 0x14C
};

void sub_00000001409D9D50(sub_00000001409DA680_Unit* pUnit, int nTileX, int nTileY);   // 0x00000001409D9D50

// 0x00000001409DA680
int sub_00000001409DA680(sub_00000001409DA680_Position* pPosition, sub_00000001409DA680_Unit* pUnit)
{
    int nX = pPosition->nX << 2;
    int nY = pPosition->nY << 2;
    sub_00000001409D9D50(pUnit, nX >> 8, nY >> 8);
    pUnit->nY = nY;
    pUnit->nX = nX;
    return 0;
}
