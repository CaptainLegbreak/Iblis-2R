// Breaks into the debugger when 0x14100C750 reports a problem. The flag sits in the frame at rsp+0x20, not in a
// home slot, so all four register parameters exist (unused here); a larger flag record draws a /GS cookie.

extern "C" void __debugbreak();
bool sub_000000014100C750(bool* pResult);   // 0x000000014100C750

// 0x000000014100F530
void sub_000000014100F530(void* pUnused1, void* pUnused2, void* pUnused3, void* pUnused4)
{
    bool bResult = false;
    if (sub_000000014100C750(&bResult))
    {
        __debugbreak();
    }
}
