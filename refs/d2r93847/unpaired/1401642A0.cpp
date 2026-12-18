extern "C" void __debugbreak();
#pragma intrinsic(__debugbreak)

bool sub_0000000140165690(bool* pValue);   // 0x0000000140165690

// 0x00000001401642A0
int sub_00000001401642A0(int nValue)
{
    if (nValue < 0)
    {
        bool bValue = false;
        if (sub_0000000140165690(&bValue))
        {
            __debugbreak();
        }
    }

    return nValue;
}
