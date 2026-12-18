extern "C" void __debugbreak();
#pragma intrinsic(__debugbreak)

bool sub_00000001411AD700(bool* pValue);   // 0x00000001411AD700
// Read as mov eax + test: likely a std::atomic<int> in the original; volatile stands in.
extern volatile int g_0000000143559B64;   // 0x0000000143559B64

// 0x0000000141C90F90
void sub_0000000141C90F90()
{
    if (g_0000000143559B64)
    {
        bool bValue = false;
        if (sub_00000001411AD700(&bValue))
        {
            __debugbreak();
        }
    }
}
