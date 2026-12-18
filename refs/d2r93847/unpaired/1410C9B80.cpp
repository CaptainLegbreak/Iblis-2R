// Breaks into the debugger when 0x1410AD7C0 reports a problem. The flag sits in the frame at rsp+0x20, not in a
// home slot, so all four register parameters exist (unused here); a larger flag record draws a /GS cookie.

extern "C" void __debugbreak();
bool sub_00000001410AD7C0(bool* pResult);   // 0x00000001410AD7C0

// 0x00000001410C9B80
void sub_00000001410C9B80(void* pUnused1, void* pUnused2, void* pUnused3, void* pUnused4)
{
    bool bResult = false;
    if (sub_00000001410AD7C0(&bResult))
    {
        __debugbreak();
    }
}
