// Breaks into the debugger when 0x1409648E0 reports a problem; returns 0. The flag sits in rdx's home slot, so
// there is one (unused) parameter.

extern "C" void __debugbreak();
bool sub_00000001409648E0(bool* pResult);   // 0x00000001409648E0

// 0x0000000140965760
int sub_0000000140965760(void* pUnused1)
{
    bool bResult = false;
    if (sub_00000001409648E0(&bResult))
    {
        __debugbreak();
    }

    return 0;
}
