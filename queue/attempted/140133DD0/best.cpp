struct HWND__;
struct tagRECT
{
    int left;
    int top;
    int right;
    int bottom;
};
struct D2UIPointStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04

    D2UIPointStrc() = default;
    D2UIPointStrc(int x, int y) : nX(x), nY(y) {}
};
struct D2UIRectStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
    int nWidth;                             // 0x08
    int nHeight;                            // 0x0C
};
struct Size_140060AD0
{
    int nWidth;                             // 0x00
    int nHeight;                            // 0x04
};
union PointU
{
    D2UIPointStrc tPoint;
    unsigned long long nBits;
    PointU() = default;
    PointU(const D2UIPointStrc& t) : tPoint(t) {}
};
union SizeU { Size_140060AD0 tSize; unsigned long long nBits; };
extern "C" __declspec(dllimport) int __stdcall GetClientRect(HWND__* hWnd, tagRECT* pRect);
extern "C" __declspec(dllimport) int __stdcall ClientToScreen(HWND__* hWnd, D2UIPointStrc* pPoint);
extern "C" __declspec(dllimport) int __stdcall LogicalToPhysicalPoint(HWND__* hWnd, D2UIPointStrc* pPoint);
extern "C" __declspec(dllimport) int __stdcall SetPhysicalCursorPos(int x, int y);
Size_140060AD0 sub_0000000140060AD0();   // 0x0000000140060AD0
Size_140060AD0 sub_0000000140060B60();   // 0x0000000140060B60
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
extern unsigned char g_0000000141DEBB2D;   // 0x0000000141DEBB2D
extern D2UIPointStrc g_0000000141DEBB30;   // 0x0000000141DEBB30
extern D2UIRectStrc g_0000000141DEBB90;   // 0x0000000141DEBB90
extern HWND__* g_0000000141E07BB8;   // 0x0000000141E07BB8
extern HWND__* g_0000000141E37328;   // 0x0000000141E37328
extern HWND__* g_0000000141E3F418;   // 0x0000000141E3F418
extern D2UIPointStrc g_0000000141E3F420;   // 0x0000000141E3F420

inline int W(const Size_140060AD0& t) { return t.nWidth; }
inline int H(const Size_140060AD0& t) { return t.nHeight; }
inline int W(const D2UIPointStrc& t) { return t.nX; }
inline int H(const D2UIPointStrc& t) { return t.nY; }
inline int W(const SizeU& t) { return t.tSize.nWidth; }
inline int H(const SizeU& t) { return t.tSize.nHeight; }
inline int W(const PointU& t) { return t.tPoint.nX; }
inline int H(const PointU& t) { return t.tPoint.nY; }
inline D2UIPointStrc Place(const D2UIPointStrc& tPos, Size_140060AD0 tSize, D2UIRectStrc tView)
{
    int nX = 0;
    int nY = 0;
    if (tSize.nWidth != 0 && tSize.nHeight != 0)
    {
        nX = tPos.nX * tView.nWidth / tSize.nWidth + tView.nX;
        nY = tPos.nY * tView.nHeight / tSize.nHeight + tView.nY;
    }
    return D2UIPointStrc(nX, nY);
}
// Moves the system's cursor to a place in a window's client area.
inline void MoveCursor(HWND__* hWnd, PointU tArg)
{
    D2UIPointStrc tPoint; tPoint.nX = tArg.tPoint.nX; tPoint.nY = (int)(tArg.nBits >> 32);
    g_0000000141E3F418 = hWnd;
    g_0000000141E3F420 = tPoint;
    ClientToScreen(hWnd, &tPoint);
    if (LogicalToPhysicalPoint(g_0000000141E3F418, &tPoint))
        SetPhysicalCursorPos(tPoint.nX, tPoint.nY);
}

// Keeps the mouse point inside the focused rectangle, stores it, and moves the system's cursor to the same place in the window.
// 0x0000000140133DD0
void sub_0000000140133DD0(PointU tArg)
{
    D2UIPointStrc tPos = tArg.tPoint; PointU& tU = tArg;
    const int nInX = (int)tArg.nBits; const int nInY = tPos.nY;
    if (g_0000000141DCF25F && g_0000000141DEBB2D)
    {
        const D2UIRectStrc& r = g_0000000141DEBB90;
        const int nRight = r.nX + r.nWidth;
        int nX = r.nX; if (!(nInX < r.nX)) { nX = nInX; if (nRight < nX) nX = nRight; }
        const int nBottom = r.nY + r.nHeight;
        int nY = r.nY; if (!(nInY < r.nY)) { nY = tArg.tPoint.nY; if (nBottom < nInY) nY = nBottom; }
        tPos = D2UIPointStrc(nX, nY);
    }
    g_0000000141DEBB30 = tPos;
    tagRECT tClient;
    GetClientRect(g_0000000141E07BB8, &tClient);
    const int nWidth = tClient.right - tClient.left;
    const int nHeight = tClient.bottom - tClient.top;
    const Size_140060AD0 tSize = sub_0000000140060AD0();
    const auto tView = sub_0000000140060B60();
    const int nLeft = (nWidth - W(tView)) / 2;
    const int nTop = (nHeight - H(tView)) / 2;
    const D2UIPointStrc tPlace = Place(tPos, tSize, { nLeft, nTop, W(tView), H(tView) });
    MoveCursor(g_0000000141E37328, tPlace);
}
