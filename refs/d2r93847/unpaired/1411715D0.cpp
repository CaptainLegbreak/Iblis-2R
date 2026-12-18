// Breaks into the debugger when 0x1411713C0 reports a problem. Where the flag sits (a free home slot, or the
// frame when all four are parameters) gives the parameter count; the parameters are unused here.

extern "C" void __debugbreak();
bool sub_00000001411713C0(bool* pResult);   // 0x00000001411713C0

// 0x00000001411715D0
int sub_00000001411715D0(void* pUnused1, void* pUnused2, void* pUnused3)
{
    bool bResult = false;
    if (sub_00000001411713C0(&bResult))
    {
        __debugbreak();
    }

    return 0;
}
