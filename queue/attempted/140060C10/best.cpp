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
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern float g_0000000141DEF328;   // 0x0000000141DEF328
extern HWND__* g_0000000141E07BB8;   // 0x0000000141E07BB8

struct Size_140060C10
{
    int nWidth;
    int nHeight;
};

struct Point_140060C10
{
    int nX;
    int nY;
};

Size_140060C10 sub_0000000140060AD0();   // 0x0000000140060AD0
Size_140060C10 sub_0000000140060B60();   // 0x0000000140060B60

inline bool SpriteMode_140060C10()
{
    if (g_0000000141E076A8)
        return g_0000000141E076A8->bEnabled;
    return g_0000000141DEF328 > 0.0f;
}

inline Size_140060C10 GetClientSize_140060C10()
{
    tagRECT tRect;
    GetClientRect(g_0000000141E07BB8, &tRect);
    Size_140060C10 tSize = { tRect.right - tRect.left, tRect.bottom - tRect.top };
    return tSize;
}

struct Rect_140060C10
{
    int nX;
    int nY;
    int nWidth;
    int nHeight;
};

inline void ToGame_140060C10(Point_140060C10* pResult, Point_140060C10 tPoint, const Rect_140060C10& tView, const Size_140060C10& tGame)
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
// 0x0000000140060C10
Point_140060C10 sub_0000000140060C10(Point_140060C10 tPoint)
{
    Size_140060C10 tWindow = GetClientSize_140060C10();
    Size_140060C10 tGame = sub_0000000140060AD0();
    Size_140060C10 tSize = sub_0000000140060B60();
    Rect_140060C10 tView = { (tWindow.nWidth - tSize.nWidth) / 2, (tWindow.nHeight - tSize.nHeight) / 2, tSize.nWidth, tSize.nHeight };
    Point_140060C10 tResult;
    ToGame_140060C10(&tResult, tPoint, tView, tGame);
    if (!SpriteMode_140060C10())
        return tResult;
    float fBand = (float)tGame.nHeight * (19.0f / 9.0f);
    float fLeft = ((float)tGame.nWidth - fBand) * 0.5f;
    int nLeft = (int)fLeft;
    int nRight = (int)(fLeft + fBand);
    Point_140060C10 tClamped = { tResult.nX < nLeft ? nLeft : (nRight < tResult.nX ? nRight : tResult.nX), tResult.nY };
    return tClamped;
}
