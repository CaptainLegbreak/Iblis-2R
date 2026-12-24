// At exit: unloads the library held at 0x00000001425325F0 and clears the handle.
struct HINSTANCE__;
extern "C" __declspec(dllimport) int FreeLibrary(HINSTANCE__* hLibModule);
extern HINSTANCE__* g_00000001425325F0;   // 0x00000001425325F0

// 0x000000014154CAC0
void sub_000000014154CAC0()
{
    if (g_00000001425325F0)
    {
        FreeLibrary(g_00000001425325F0);
        g_00000001425325F0 = 0;
    }
}
