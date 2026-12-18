// iblis: std:c++17
extern "C" void __debugbreak();
#pragma intrinsic(__debugbreak)

bool sub_0000000140650210();   // 0x0000000140650210
bool sub_000000014025DF40(bool* pValue);   // 0x000000014025DF40

// 0x000000014025E170
void sub_000000014025E170(void* pUnused)
{
    if (sub_0000000140650210() != 1)
    {
        bool bValue = false;
        if (sub_000000014025DF40(&bValue))
        {
            __debugbreak();
        }
    }
}
