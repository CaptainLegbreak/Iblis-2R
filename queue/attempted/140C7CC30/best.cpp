union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860;   // 0x0000000141C2D860

// Inlined across files (LTCG).
inline unsigned long long TIME_GetNanoseconds()
{
    _LARGE_INTEGER tCounter;
    QueryPerformanceCounter(&tCounter);
    const unsigned long long nCounter = tCounter.QuadPart;
    const unsigned long long nFrequency = g_0000000141C2D860();
    const unsigned long long nWhole = nCounter / nFrequency;
    const unsigned long long nPart = nCounter % nFrequency;
    return nWhole * 1000000000 + nPart * 1000000000 / nFrequency;
}

int sub_00000001400609B0();   // 0x00000001400609B0
int sub_0000000140060A40();   // 0x0000000140060A40

struct sub_0000000140154A50_Node;
float sub_0000000140154A50(sub_0000000140154A50_Node* pNode);   // 0x0000000140154A50

struct Rect_140C7CC30
{
    float fLeft, fTop, fRight, fBottom;
};
struct Widget_140C7CC30
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Refresh();                 // 0x30
    char pad08[0x30 - 0x08];
    sub_0000000140154A50_Node* pParent;     // 0x30
    char pad38[0x50 - 0x38];
    bool bVisible;                          // 0x50
    char pad51[0x58 - 0x51];
    Widget_140C7CC30** ppChildren;          // 0x58
    unsigned long long nChildren;           // 0x60
    char pad68[0x78 - 0x68];
    int nWidth;                             // 0x78
    int nHeight;                            // 0x7C
    float fScale;                           // 0x80
    char pad84[4];
    Rect_140C7CC30 tRect;                   // 0x88
    char pad98[0xA8 - 0x98];
    bool bFitToScreen;                      // 0xA8
    char padA9[7];
    bool bFading;                           // 0xB0
    char padB1[3];
    float fAlpha;                           // 0xB4
    unsigned long long nStartTime;          // 0xB8
    Rect_140C7CC30 tSavedRect;              // 0xC0
    char padD0[0xE4 - 0xD0];
    unsigned long long nPending;            // 0xE4
    bool bPending;                          // 0xEC
};
void sub_00000001405F84D0(Widget_140C7CC30* pThis, unsigned long long* pOut);   // 0x00000001405F84D0

// Restores the saved rectangle, restarts the fade clock, refits the size to the screen when asked, then refreshes the
// visible children.
// 0x0000000140C7CC30
void sub_0000000140C7CC30(Widget_140C7CC30* pThis)
{
    pThis->tRect = pThis->tSavedRect;
    unsigned long long nNow = TIME_GetNanoseconds();
    pThis->bFading = false;
    pThis->fAlpha = 1.0f;
    pThis->nStartTime = nNow;
    pThis->nPending = 0;
    pThis->bPending = false;
    if (pThis->bFitToScreen)
    {
        int nScreenWidth = sub_00000001400609B0();
        int nScreenHeight = sub_0000000140060A40();
        unsigned long long nOut = 0;
        sub_00000001405F84D0(pThis, &nOut);
        float fScale = (pThis->pParent ? sub_0000000140154A50(pThis->pParent) : 1.0f) * pThis->fScale;
        pThis->nWidth = (int)((float)nScreenWidth / fScale);
        pThis->nHeight = (int)((float)nScreenHeight / fScale);
    }
    Widget_140C7CC30** pp = pThis->ppChildren;
    Widget_140C7CC30** ppEnd = pp + pThis->nChildren;
    for (; pp != ppEnd; ++pp)
    {
        if ((*pp)->bVisible)
            (*pp)->Refresh();
    }
}
