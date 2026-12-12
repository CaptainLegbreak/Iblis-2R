struct Coord_140FA7000
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};

struct Target_140FA7000
{
    char pad00[0x10];                       // 0x00
    int nType;                              // 0x10
    char pad14[0x64];                       // 0x14
    Coord_140FA7000 tCoord;                 // 0x78
};

struct Owner_140FA7000
{
    char pad00[0x204];                      // 0x00
    Coord_140FA7000 tCoord;                 // 0x204
    char pad20C[0x2C];                      // 0x20C
    Target_140FA7000* pTarget;              // 0x238
};

void sub_0000000141064BB0(Target_140FA7000* pTarget);   // 0x0000000141064BB0
void sub_0000000140FA7D20(Owner_140FA7000* pOwner);   // 0x0000000140FA7D20
void sub_00000001407EC940(Owner_140FA7000* pOwner);   // 0x00000001407EC940
// iblis: differs the original passes the owner in rcx

// Inlined across files (LTCG).
inline void Target_SetCoord(Target_140FA7000* pTarget, int nX, int nY)
{
    pTarget->tCoord.nX = nX;
    pTarget->tCoord.nY = nY;
}

// 0x0000000140FA7000
bool sub_0000000140FA7000(Owner_140FA7000* pOwner)
{
    Target_140FA7000* pTarget = pOwner->pTarget;
    if (pTarget && pTarget->nType == 6)
    {
        const int nX = pOwner->tCoord.nX;
        const int nY = pOwner->tCoord.nY;
        Target_SetCoord(pTarget, nX, nY);
        sub_0000000141064BB0(pTarget);
    }

    sub_0000000140FA7D20(pOwner);
    sub_00000001407EC940(pOwner);
    return true;
}
