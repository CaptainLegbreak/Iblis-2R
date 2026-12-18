extern "C" void __debugbreak();
#pragma intrinsic(__debugbreak)

bool sub_0000000140EFA6F0(bool* pValue);   // 0x0000000140EFA6F0
// Read as mov eax + test: likely a std::atomic<int> in the original; volatile stands in.
extern volatile int g_0000000142807398;   // 0x0000000142807398

// 0x0000000140EF8990
void sub_0000000140EF8990(void* pUnused1, void* pUnused2)
{
    if (g_0000000142807398 > 0)
    {
        bool bValue = false;
        if (sub_0000000140EFA6F0(&bValue))
        {
            __debugbreak();
        }
    }
}
