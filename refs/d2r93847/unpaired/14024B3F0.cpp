extern "C" void __debugbreak();
#pragma intrinsic(__debugbreak)

bool sub_0000000140667E30();   // 0x0000000140667E30
bool sub_000000014024A7E0(bool* pValue);   // 0x000000014024A7E0

// 0x000000014024B3F0
void sub_000000014024B3F0(void* pUnused)
{
    if (!sub_0000000140667E30())
    {
        bool bValue = false;
        if (sub_000000014024A7E0(&bValue))
        {
            __debugbreak();
        }
    }
}
