// From Iblis-Codex's WINDOW_Resize (1.14d 0x004F5AA0, Source/D2Gfx/SRC/Window.cpp), with
// WINDOW_LoadGammaSettings inlined. D2R talks to its own window object instead of Win32; those
// calls are declared by address only.
struct D2RWindowRectStrc
{
    D2RWindowRectStrc() : nX(0), nY(0), nWidth(0), nHeight(0) {}
    int nX;
    int nY;
    int nWidth;
    int nHeight;
};
struct D2RWindowSizeStrc
{
    int nWidth;
    int nHeight;
};
struct D2RWindowStrc
{
    D2RWindowRectStrc GetRect();   // 0x0000000141207B20
};

bool sub_0000000141208FA0(D2RWindowStrc* pWindow);   // 0x0000000141208FA0
void WINDOW_GetResolutionSize(int nResolution, int* pWidth, int* pHeight);   // 0x00000001406577A0
void sub_000000014120BF60(D2RWindowStrc* pWindow, D2RWindowSizeStrc tSize);   // 0x000000014120BF60
int sub_0000000140656BD0(D2RWindowStrc* pWindow, int nResolution);   // 0x0000000140656BD0
void sub_000000014065BD70(int a1, int a2);   // 0x000000014065BD70
void sub_000000014065B120(int a1, int a2);   // 0x000000014065B120

extern "C" D2RWindowStrc* g_0000000143446310;   // 0x0000000143446310
extern "C" int gnResolutionMode;                // 0x000000014253F5F0
extern "C" int gnGamma;                         // 0x000000014253F604

// 0x0000000140901300
int WINDOW_Resize(int nResolution, int bForceResize)
{
    if (!bForceResize && nResolution == gnResolutionMode)
    {
        return 1;
    }

    gnResolutionMode = nResolution;

    if (!g_0000000143446310 || !sub_0000000141208FA0(g_0000000143446310))
    {
        int nWidth;
        int nHeight;
        WINDOW_GetResolutionSize(nResolution, &nWidth, &nHeight);
        D2RWindowStrc* pWindow = g_0000000143446310;
        const D2RWindowRectStrc tRect = pWindow->GetRect();
        if (tRect.nWidth <= 800 && tRect.nHeight <= 600)
        {
            D2RWindowSizeStrc tSize;
            tSize.nWidth = nWidth;
            tSize.nHeight = nHeight;
            sub_000000014120BF60(pWindow, tSize);
        }
    }

    const int bResult = sub_0000000140656BD0(g_0000000143446310, nResolution);
    sub_000000014065BD70(1, 100);
    gnGamma = 155;
    sub_000000014065B120(155, 255);
    return bResult;
}
