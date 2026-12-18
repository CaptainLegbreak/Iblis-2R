// Breaks into the debugger when 0x141171360 reports a problem. Where the flag sits (a free home slot, or the
// frame when all four are parameters) gives the parameter count; the parameters are unused here.

extern "C" void __debugbreak();
bool sub_0000000141171360(bool* pResult);   // 0x0000000141171360

// 0x0000000141171510
int sub_0000000141171510(void* pUnused1, void* pUnused2)
{
    bool bResult = false;
    if (sub_0000000141171360(&bResult))
    {
        __debugbreak();
    }

    return 0;
}
