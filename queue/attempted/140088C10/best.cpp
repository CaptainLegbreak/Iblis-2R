extern void* g_0000000141EF6E20;   // 0x0000000141EF6E20
extern "C" __declspec(dllimport) long long __stdcall PostMessageW(void* hWnd, unsigned int nMsg, unsigned long long wParam, long long lParam);

// 0x0000000140088C10
void sub_0000000140088C10()
{
    if (g_0000000141EF6E20)
        PostMessageW(g_0000000141EF6E20, 0x112, 0xF060, 0);
}
