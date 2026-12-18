// Breaks into the debugger when 0x14100C890 reports a problem. Where the flag sits (a free home slot, or the
// frame when all four are parameters) gives the parameter count; the parameters are unused here.

extern "C" void __debugbreak();
bool sub_000000014100C890(bool* pResult);   // 0x000000014100C890

// 0x000000014100ECE0
bool sub_000000014100ECE0(void* pUnused1, void* pUnused2, void* pUnused3)
{
    bool bResult = false;
    if (sub_000000014100C890(&bResult))
    {
        __debugbreak();
    }

    return false;
}
