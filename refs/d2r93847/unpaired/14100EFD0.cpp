// Breaks into the debugger when 0x14100CB50 reports a problem. Where the flag sits (a free home slot, or the
// frame when all four are parameters) gives the parameter count; the parameters are unused here.

extern "C" void __debugbreak();
bool sub_000000014100CB50(bool* pResult);   // 0x000000014100CB50

// 0x000000014100EFD0
bool sub_000000014100EFD0(void* pUnused1, void* pUnused2, void* pUnused3, void* pUnused4)
{
    bool bResult = false;
    if (sub_000000014100CB50(&bResult))
    {
        __debugbreak();
    }

    return false;
}
