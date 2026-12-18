// Breaks into the debugger when 0x14141CB50 reports a problem. Where the flag sits (a free home slot, or the
// frame when all four are parameters) gives the parameter count; the parameters are unused here.

extern "C" void __debugbreak();
bool sub_000000014141CB50(bool* pResult);   // 0x000000014141CB50

// 0x000000014141CE00
void sub_000000014141CE00(void* pUnused1, void* pUnused2)
{
    bool bResult = false;
    if (sub_000000014141CB50(&bResult))
    {
        __debugbreak();
    }
}
