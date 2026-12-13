struct HWND__;

extern "C" __declspec(dllimport) long long GetWindowLongPtrW(HWND__* hWnd, int nIndex);

struct sub_00000001400A4640_WindowData
{
    unsigned char aUnknown00[0x7C];
    int nState;                             // 0x7C
};

struct sub_00000001400A4640_Size
{
    int nWidth;
    int nHeight;
};

extern HWND__* g_0000000141EF6E20;   // 0x0000000141EF6E20

int sub_00000001400A3C50(const char* szBuffer, const char* szFormat, ...);   // 0x00000001400A3C50
void sub_0000000140BB6060(HWND__* hWnd, sub_00000001400A4640_Size tSize);   // 0x0000000140BB6060

// 0x00000001400A4640
void sub_00000001400A4640(const char* szText)
{
    int nWidth;
    int nHeight;
    if (sub_00000001400A3C50(szText, "%dx%d", &nWidth, &nHeight) == 2)
    {
        if (!g_0000000141EF6E20
            || reinterpret_cast<sub_00000001400A4640_WindowData*>(GetWindowLongPtrW(g_0000000141EF6E20, -21))->nState == 0)
        {
            sub_00000001400A4640_Size tSize;
            tSize.nWidth = nWidth;
            tSize.nHeight = nHeight;
            sub_0000000140BB6060(g_0000000141EF6E20, tSize);
        }
    }
}
