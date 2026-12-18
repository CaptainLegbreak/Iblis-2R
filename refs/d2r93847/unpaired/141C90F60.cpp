extern "C" void __debugbreak();
#pragma intrinsic(__debugbreak)

bool sub_00000001411A9D50(bool* pValue);   // 0x00000001411A9D50
// Read as mov eax + test: likely a std::atomic<int> in the original; volatile stands in.
extern volatile int g_0000000143559B5C;   // 0x0000000143559B5C

// 0x0000000141C90F60
void sub_0000000141C90F60()
{
    if (g_0000000143559B5C)
    {
        bool bValue = false;
        if (sub_00000001411A9D50(&bValue))
        {
            __debugbreak();
        }
    }
}
