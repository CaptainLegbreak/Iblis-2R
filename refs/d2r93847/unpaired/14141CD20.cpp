// Breaks into the debugger when 0x14141CC40 reports a problem. Where the flag sits (a free home slot, or the
// frame when all four are parameters) gives the parameter count; the parameters are unused here.

extern "C" void __debugbreak();
bool sub_000000014141CC40(bool* pResult);   // 0x000000014141CC40

// 0x000000014141CD20
void sub_000000014141CD20(void* pUnused1, void* pUnused2, void* pUnused3, void* pUnused4)
{
    bool bResult = false;
    if (sub_000000014141CC40(&bResult))
    {
        __debugbreak();
    }
}
