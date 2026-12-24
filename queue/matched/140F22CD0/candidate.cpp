struct Coord_140F22CD0
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};

struct Target_140F22CD0
{
    char pad00[0x10];                       // 0x00
    int nType;                              // 0x10
    char pad14[0x64];                       // 0x14
    Coord_140F22CD0 tCoord;                 // 0x78
};

struct Owner_140F22CD0
{
    char pad00[0x204];                      // 0x00
    Coord_140F22CD0 tCoord;                 // 0x204
    char pad20C[0x2C];                      // 0x20C
    Target_140F22CD0* pTarget;              // 0x238
};

void sub_0000000140FE08E0(Target_140F22CD0* pTarget);   // 0x0000000140FE08E0
void Refresh(Owner_140F22CD0* pOwner);   // 0x0000000140F239F0
void sub_000000014077B820(Owner_140F22CD0* pOwner);   // 0x000000014077B820
// iblis: differs the original passes the owner in rcx

// Inlined across files (LTCG).
inline void Target_SetCoord(Target_140F22CD0* pTarget, int nX, int nY)
{
    pTarget->tCoord.nX = nX;
    pTarget->tCoord.nY = nY;
}

// 0x0000000140F22CD0
bool sub_0000000140F22CD0(Owner_140F22CD0* pOwner)
{
    Target_140F22CD0* pTarget = pOwner->pTarget;
    if (pTarget && pTarget->nType == 6)
    {
        const int nX = pOwner->tCoord.nX;
        const int nY = pOwner->tCoord.nY;
        Target_SetCoord(pTarget, nX, nY);
        sub_0000000140FE08E0(pTarget);
    }

    Refresh(pOwner);
    sub_000000014077B820(pOwner);
    return true;
}
