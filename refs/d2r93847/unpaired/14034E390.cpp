extern "C" void __debugbreak();
#pragma intrinsic(__debugbreak)

struct D2UnitStrc
{
    char _unk0x00[0x8];
    int dwUnitId;                                    // +0x08
};

bool sub_0000000140345550(bool* pValue);   // 0x0000000140345550

// 0x000000014034E390
void sub_000000014034E390(D2UnitStrc* pUnit, int nUnitGUID)
{
    if (!pUnit)
    {
        bool bValue = pUnit != nullptr;
        if (sub_0000000140345550(&bValue))
        {
            __debugbreak();
        }

        return;
    }

    pUnit->dwUnitId = nUnitGUID;
}
