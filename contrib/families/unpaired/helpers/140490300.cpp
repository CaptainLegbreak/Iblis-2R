struct D2GameStrc;
struct D2UnitStrc
{
    char pad00[0xE8];
    unsigned int dwOwnerType;               // +0xE8
    unsigned int dwOwnerId;                 // +0xEC
    char padF0[0x38];
    unsigned int dwFlags2;                  // +0x128
};
D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, unsigned int nUnitType, unsigned int nUnitId);   // 0x000000014032BC80

// 93847: 0x0000000140490300 (no function here; every other marker is this build's)
D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (pUnit->dwFlags2 & 0x400)
        return sub_000000014032BC80(pGame, pUnit->dwOwnerType, pUnit->dwOwnerId);
    return nullptr;
}
