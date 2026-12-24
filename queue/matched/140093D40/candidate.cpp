struct HWND__;

extern "C" __declspec(dllimport) long long GetWindowLongPtrW(HWND__* hWnd, int nIndex);

struct sub_0000000140093D40_WindowData
{
    unsigned char aUnknown00[0x7C];
    int nState;                             // 0x7C
};

struct sub_0000000140093D40_Size
{
    int nWidth;
    int nHeight;
};

extern HWND__* g_0000000141E07BB8;   // 0x0000000141E07BB8

int sub_0000000140093350(const char* szBuffer, const char* szFormat, ...);   // 0x0000000140093350
void sub_0000000140B3C160(HWND__* hWnd, sub_0000000140093D40_Size tSize);   // 0x0000000140B3C160

// 0x0000000140093D40
void sub_0000000140093D40(const char* szText)
{
    int nWidth;
    int nHeight;
    if (sub_0000000140093350(szText, "%dx%d", &nWidth, &nHeight) == 2)
    {
        if (!g_0000000141E07BB8
            || reinterpret_cast<sub_0000000140093D40_WindowData*>(GetWindowLongPtrW(g_0000000141E07BB8, -21))->nState == 0)
        {
            sub_0000000140093D40_Size tSize;
            tSize.nWidth = nWidth;
            tSize.nHeight = nHeight;
            sub_0000000140B3C160(g_0000000141E07BB8, tSize);
        }
    }
}
