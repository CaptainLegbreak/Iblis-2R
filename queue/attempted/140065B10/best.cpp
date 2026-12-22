struct HWND__;
struct tagRECT
{
    long left;
    long top;
    long right;
    long bottom;
};
extern "C" __declspec(dllimport) int __stdcall GetClientRect(HWND__* hWnd, tagRECT* pRect);

struct UI
{
    char unk0x00[0xB9];
    bool bEnabled;                          // 0xB9
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
extern float g_0000000141EDE590;   // 0x0000000141EDE590
extern HWND__* g_0000000141EF6E20;   // 0x0000000141EF6E20

struct Size_140065B10
{
    int nWidth;
    int nHeight;
};

struct Point_140065B10
{
    int nX;
    int nY;
};

Size_140065B10 sub_00000001400659D0();   // 0x00000001400659D0
Size_140065B10 sub_0000000140065A60();   // 0x0000000140065A60

inline bool SpriteMode_140065B10()
{
    if (g_0000000141EF6910)
        return g_0000000141EF6910->bEnabled;
    return g_0000000141EDE590 > 0.0f;
}

inline Size_140065B10 GetClientSize_140065B10()
{
    tagRECT tRect;
    GetClientRect(g_0000000141EF6E20, &tRect);
    Size_140065B10 tSize = { tRect.right - tRect.left, tRect.bottom - tRect.top };
    return tSize;
}

struct Rect_140065B10
{
    int nX;
    int nY;
    int nWidth;
    int nHeight;
};

inline void ToGame_140065B10(Point_140065B10* pResult, Point_140065B10 tPoint, const Rect_140065B10& tView, const Size_140065B10& tGame)
{
    *pResult = {};
    if (tView.nWidth && tView.nHeight)
    {
        pResult->nX = (tPoint.nX - tView.nX) * tGame.nWidth / tView.nWidth;
        pResult->nY = (tPoint.nY - tView.nY) * tGame.nHeight / tView.nHeight;
    }
}

// Turns a point in the window's client area into a point in the game's resolution: the drawn area is centred in
// the window, and in sprite mode x is kept within the 19:9 band at the middle of the game's width.
// 0x0000000140065B10
Point_140065B10 sub_0000000140065B10(Point_140065B10 tPoint)
{
    Size_140065B10 tWindow = GetClientSize_140065B10();
    Size_140065B10 tGame = sub_00000001400659D0();
    Size_140065B10 tSize = sub_0000000140065A60();
    Rect_140065B10 tView = { (tWindow.nWidth - tSize.nWidth) / 2, (tWindow.nHeight - tSize.nHeight) / 2, tSize.nWidth, tSize.nHeight };
    Point_140065B10 tResult;
    ToGame_140065B10(&tResult, tPoint, tView, tGame);
    if (!SpriteMode_140065B10())
        return tResult;
    float fBand = (float)tGame.nHeight * (19.0f / 9.0f);
    float fLeft = ((float)tGame.nWidth - fBand) * 0.5f;
    int nLeft = (int)fLeft;
    int nRight = (int)(fLeft + fBand);
    Point_140065B10 tClamped = { tResult.nX < nLeft ? nLeft : (nRight < tResult.nX ? nRight : tResult.nX), tResult.nY };
    return tClamped;
}
