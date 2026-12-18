struct D2MissileDataStrc
{
    unsigned char pad0000[0x10];
    short nTotalFrames;
    unsigned short pad0012;
    float fRemainingMilliseconds;
};
struct D2UnitStrc
{
    unsigned char pad0000[0x10];
    const D2MissileDataStrc* pMissileData;
};
int UNITS_GetUnitType(const D2UnitStrc* pUnit); // 0x000000014034B9D0
bool AssertMissileUnit(const bool* pCheck, ...); // 0x00000001403B9D30
bool AssertMissileData(const bool* pCheck, ...); // 0x00000001403B9100
float RoundUpFrame(float fFrames); // 0x00000001412DF34C
void __debugbreak();
#pragma intrinsic(__debugbreak)

// 0x00000001403BB1E0
int MISSILE_GetFramesLeft(const D2UnitStrc* pMissile)
{
    if (!pMissile || UNITS_GetUnitType(pMissile) != 3)
    {
        const bool bValid = false;
        if (AssertMissileUnit(&bValid))
            __debugbreak();
    }
    if (!pMissile || UNITS_GetUnitType(pMissile) != 3)
        return 0;
    const auto* pData = pMissile->pMissileData;
    if (!pData)
    {
        const bool bValid = pData != nullptr;
        if (AssertMissileData(&bValid))
            __debugbreak();
        return 0;
    }
    return static_cast<int>(RoundUpFrame(pData->fRemainingMilliseconds / 40.0f));
}
