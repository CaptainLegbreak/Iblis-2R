extern "C" void __debugbreak();
#pragma intrinsic(__debugbreak)

bool sub_000000014061C4D0(void* pGame, void* pValue);   // 0x000000014061C4D0
bool sub_00000001402D00B0(bool* pValue);   // 0x00000001402D00B0
void sub_00000001402D3A00();   // 0x00000001402D3A00

// 0x00000001402D2900
void sub_00000001402D2900(void* pGame, void* pValue)
{
    if (!sub_000000014061C4D0(pGame, pValue))
    {
        bool bValue = false;
        if (sub_00000001402D00B0(&bValue))
        {
            __debugbreak();
        }
    }

    sub_00000001402D3A00();
}
