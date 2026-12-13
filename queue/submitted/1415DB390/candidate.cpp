// At exit: unloads the library held at 0x0000000142622188 and clears the handle.
struct HINSTANCE__;
extern "C" __declspec(dllimport) int FreeLibrary(HINSTANCE__* hLibModule);
extern HINSTANCE__* g_0000000142622188;   // 0x0000000142622188

// 0x00000001415DB390
void sub_00000001415DB390()
{
    if (g_0000000142622188)
    {
        FreeLibrary(g_0000000142622188);
        g_0000000142622188 = 0;
    }
}
