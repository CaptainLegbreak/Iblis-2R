// Breaks into the debugger when 0x14100C6F0 reports a problem. Where the flag sits (a free home slot, or the
// frame when all four are parameters) gives the parameter count; the parameters are unused here.

extern "C" void __debugbreak();
bool sub_000000014100C6F0(bool* pResult);   // 0x000000014100C6F0

// 0x0000000141010F80
int sub_0000000141010F80(void* pUnused1, void* pUnused2, void* pUnused3)
{
    bool bResult = false;
    if (sub_000000014100C6F0(&bResult))
    {
        __debugbreak();
    }

    return 0;
}
