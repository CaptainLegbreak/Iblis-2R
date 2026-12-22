struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[4];
    int dwUnitId;                           // 0x08
    char unk0x0C[0x124 - 0x0C];
    unsigned int dwFlags;                   // 0x124
    char unk0x128[4];
    int nOwnerGUID;                         // 0x12C
};
struct D2GameStrc
{
    char unk0x00[0x170];
    int nFrame;                             // 0x170
    char unk0x174[0x19410 - 0x174];
    char tArena[1];                         // 0x19410
};
struct AiParams_1403EF800
{
    char unk0x00[0x1AF];
    bool bAlwaysHit;                        // 0x1AF
    bool bCheckArena;                       // 0x1B0
};

int sub_00000001402CB570(void* pArena, int nOwner, int nTargetId, int nTargetType, int nFrame);   // 0x00000001402CB570
struct Unit_1402D7840;
struct Target_1402D7840;
int sub_00000001402D7840(Unit_1402D7840* pUnit, const Target_1402D7840* pTarget);   // 0x00000001402D7840
int sub_0000000140379B10(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, bool bCheckHostile);   // 0x0000000140379B10

// 0x00000001403EF800
int sub_00000001403EF800(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pAttacker, D2UnitStrc* pTarget, AiParams_1403EF800* pParams)
{
    if (!pTarget)
        return 0;
    unsigned int dwFlags = pTarget->dwFlags;
    if (!(dwFlags & 8))
        return 0;
    if (!(dwFlags & 4))
        return 0;
    if (pParams->bCheckArena) {
        int nFrame = pGame->nFrame;
        int nOwner;
        if (pUnit)
            nOwner = pUnit->nOwnerGUID;
        else
            nOwner = -1;
        if (!sub_00000001402CB570(pGame->tArena, nOwner, pTarget->dwUnitId, pTarget->dwUnitType, nFrame))
            return 0;
    }
    if (sub_00000001402D7840(reinterpret_cast<Unit_1402D7840*>(pUnit), reinterpret_cast<const Target_1402D7840*>(pTarget)))
        return 0;
    if (pAttacker && !sub_0000000140379B10(pGame, pAttacker, pTarget, true) && !pParams->bAlwaysHit)
        return 0;
    return 1;
}
