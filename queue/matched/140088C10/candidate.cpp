struct HWND__;
extern HWND__* g_0000000141EF6E20;   // 0x0000000141EF6E20
extern "C" __declspec(dllimport) int __stdcall PostMessageW(HWND__* hWnd, unsigned int nMsg, unsigned long long wParam, long long lParam);

// 0x0000000140088C10
void sub_0000000140088C10()
{
    if (g_0000000141EF6E20)
        PostMessageW(g_0000000141EF6E20, 0x112, 0xF060, 0);
}
