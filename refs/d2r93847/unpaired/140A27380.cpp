// Breaks into the debugger when 0x140A272E0 reports a problem.

extern "C" void __debugbreak();
bool sub_0000000140A272E0(bool* pResult);   // 0x0000000140A272E0

// 0x0000000140A27380
void sub_0000000140A27380(void* pUnused)
{
    bool bResult = false;
    if (sub_0000000140A272E0(&bResult))
    {
        __debugbreak();
    }
}
