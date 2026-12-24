struct sub_00000001400977A0_WindowData
{
    unsigned char aUnknown00[0x7C];
    int nState;
};

struct HWND__;

extern "C" __declspec(dllimport) long long GetWindowLongPtrW(HWND__* hWnd, int nIndex);

// The main window.
extern HWND__* g_0000000141E37328;   // 0x0000000141E37328

inline sub_00000001400977A0_WindowData* sub_00000001400977A0_GetWindowData(HWND__* hWnd)
{
    return reinterpret_cast<sub_00000001400977A0_WindowData*>(GetWindowLongPtrW(hWnd, -21));   // GWLP_USERDATA
}

// 0x00000001400977A0
bool sub_00000001400977A0()
{
    HWND__* hWnd = static_cast<HWND__*>((void*)g_0000000141E37328);
    int nState = sub_00000001400977A0_GetWindowData(hWnd)->nState != 0 ? sub_00000001400977A0_GetWindowData(hWnd)->nState : 0;
    return nState == 0;
}
