// Breaks into the debugger when 0x14096B870 reports a problem; returns 0. The flag sits in rdx's home slot, so
// there is one (unused) parameter.

extern "C" void __debugbreak();
bool sub_000000014096B870(bool* pResult);   // 0x000000014096B870

// 0x000000014096E0E0
int sub_000000014096E0E0(void* pUnused1)
{
    bool bResult = false;
    if (sub_000000014096B870(&bResult))
    {
        __debugbreak();
    }

    return 0;
}
