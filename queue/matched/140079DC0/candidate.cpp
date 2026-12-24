struct HWND__;
extern HWND__* g_0000000141E07BB8;   // 0x0000000141E07BB8
extern "C" __declspec(dllimport) int __stdcall PostMessageW(HWND__* hWnd, unsigned int nMsg, unsigned long long wParam, long long lParam);

// 0x0000000140079DC0
void sub_0000000140079DC0()
{
    if (g_0000000141E07BB8)
        PostMessageW(g_0000000141E07BB8, 0x112, 0xF060, 0);
}
