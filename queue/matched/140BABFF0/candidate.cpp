// Unloads the global module if it is loaded and clears its handle and the function pointer taken from it.
extern "C" __declspec(dllimport) int FreeLibrary(void* hLibModule);
struct sub_140BABC10_Funcs;
extern sub_140BABC10_Funcs* g_0000000141DEB0E8;   // 0x0000000141DEB0E8
extern void* g_0000000141DEB0F0;   // 0x0000000141DEB0F0

// 0x0000000140BABFF0
void sub_0000000140BABFF0()
{
    if (g_0000000141DEB0F0)
    {
        FreeLibrary(g_0000000141DEB0F0);
        g_0000000141DEB0F0 = nullptr;
        g_0000000141DEB0E8 = nullptr;
    }
}
