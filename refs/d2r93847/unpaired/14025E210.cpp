extern "C" void __debugbreak();
#pragma intrinsic(__debugbreak)

bool sub_0000000140650210();   // 0x0000000140650210
bool sub_000000014025DF70(bool* pValue);   // 0x000000014025DF70

// 0x000000014025E210
void sub_000000014025E210(void* pUnused)
{
    if (sub_0000000140650210())
    {
        bool bValue = false;
        if (sub_000000014025DF70(&bValue))
        {
            __debugbreak();
        }
    }
}
