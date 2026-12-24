// Unloads the global module if it is loaded and clears its handle and the function pointer taken from it.
extern "C" __declspec(dllimport) int FreeLibrary(void* hLibModule);
struct sub_140B31CA0_Funcs;
extern sub_140B31CA0_Funcs* g_0000000141CFBEB8;   // 0x0000000141CFBEB8
extern void* g_0000000141CFBEC0;   // 0x0000000141CFBEC0

// 0x0000000140B32080
void sub_0000000140B32080()
{
    if (g_0000000141CFBEC0)
    {
        FreeLibrary(g_0000000141CFBEC0);
        g_0000000141CFBEC0 = nullptr;
        g_0000000141CFBEB8 = nullptr;
    }
}
