// Breaks into the debugger when 0x14141CBE0 reports a problem. Where the flag sits (a free home slot, or the
// frame when all four are parameters) gives the parameter count; the parameters are unused here.

extern "C" void __debugbreak();
bool sub_000000014141CBE0(bool* pResult);   // 0x000000014141CBE0

// 0x000000014141CE20
void sub_000000014141CE20(void* pUnused1)
{
    bool bResult = false;
    if (sub_000000014141CBE0(&bResult))
    {
        __debugbreak();
    }
}
