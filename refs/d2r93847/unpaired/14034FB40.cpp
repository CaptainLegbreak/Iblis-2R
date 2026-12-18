struct D2UnitStrc
{
    unsigned char pad0000[0x124];
    unsigned int dwFlags;
};
bool AssertUnitNotNull(const bool* pResult, ...); // 0x0000000140346F90
void __debugbreak();
#pragma intrinsic(__debugbreak)

// 0x000000014034FB40
int UNITS_TestUnitFlags(const D2UnitStrc* pUnit, unsigned int nMask)
{
    if (!pUnit)
    {
        const bool bValid = pUnit != nullptr;
        if (AssertUnitNotNull(&bValid))
            __debugbreak();
        return 0;
    }
    return (pUnit->dwFlags & nMask) != 0;
}
