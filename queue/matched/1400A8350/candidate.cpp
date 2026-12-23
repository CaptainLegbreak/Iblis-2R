struct sub_00000001400A8350_WindowData
{
    unsigned char aUnknown00[0x7C];
    int nState;
};

struct HWND__;

extern "C" __declspec(dllimport) long long GetWindowLongPtrW(HWND__* hWnd, int nIndex);

// The main window.
extern HWND__* g_0000000141F26598;   // 0x0000000141F26598

inline sub_00000001400A8350_WindowData* sub_00000001400A8350_GetWindowData(HWND__* hWnd)
{
    return reinterpret_cast<sub_00000001400A8350_WindowData*>(GetWindowLongPtrW(hWnd, -21));   // GWLP_USERDATA
}

// 0x00000001400A8350
bool sub_00000001400A8350()
{
    HWND__* hWnd = static_cast<HWND__*>((void*)g_0000000141F26598);
    int nState = sub_00000001400A8350_GetWindowData(hWnd)->nState != 0 ? sub_00000001400A8350_GetWindowData(hWnd)->nState : 0;
    return nState == 0;
}
