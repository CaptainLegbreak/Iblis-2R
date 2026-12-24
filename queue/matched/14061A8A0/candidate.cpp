// iblis: std:c++17
struct Color_1405FE710
{
    float r, g, b, a;
};
struct Point_1405FE710
{
    int x;
    int y;
    Point_1405FE710() : x(0), y(0) {}
    Point_1405FE710(int nX, int nY) : x(nX), y(nY) {}
    Point_1405FE710(const Point_1405FE710& t) : x(t.x), y(t.y) {}
    Point_1405FE710& operator=(const Point_1405FE710& t) { x = t.x; y = t.y; return *this; }
    Point_1405FE710 operator+(const Point_1405FE710& t) const { Point_1405FE710 r(*this); r.x += t.x; r.y += t.y; return r; }
    Point_1405FE710& operator+=(const Point_1405FE710& t) { x += t.x; y += t.y; return *this; }
};
struct Control
{
    char unk0x000[0x579];
    bool bPressed;                          // 0x579
    bool inactive;                          // 0x57A
    char unk0x57B[0x95];
    int nCurrentFrame;                      // 0x610
    float fAlpha;                           // 0x614
    char unk0x618[4];
    Color_1405FE710 tColor;                 // 0x61C
    char unk0x62C[0xBC];
    int nFrame;                             // 0x6E8
    int nPressedFrame;                      // 0x6EC
    int nHoveredFrame;                      // 0x6F0
    int nDisabledFrame;                     // 0x6F4
    Color_1405FE710 tNormalTint;            // 0x6F8
    Color_1405FE710 tDisabledTint;          // 0x708
    char unk0x718[0x70];
    Point_1405FE710 tTextPosition;          // 0x788
    char unk0x790[0x1B8];
    Point_1405FE710 tPressedOffset;         // 0x948
    Point_1405FE710 tTextOffset;            // 0x950
    char unk0x958[0x68];
    Point_1405FE710 tTextShift;             // 0x9C0
};

struct PanelGroup
{
    char unk0x000[0x178];
    Control* pActive;                       // 0x178
};
struct UI
{
    char unk0x00[0xD0];
    PanelGroup* group;                     // 0x0D0
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

// A copy of the sum, handed on by reference (non-original: it settles the registers as the original has them).
__forceinline Point_1405FE710 CopyOf(const Point_1405FE710& tPoint)
{
    Point_1405FE710 tCopy = tPoint;
    const Point_1405FE710& tResult = tCopy;
    return tResult;
}

inline void SetFrame(Control* pControl, int nFrame)
{
    pControl->nCurrentFrame = nFrame;
    const Point_1405FE710 tShift = pControl->tTextShift;
    if (nFrame == pControl->nPressedFrame)
        pControl->tTextPosition = tShift + CopyOf(pControl->tTextOffset + pControl->tPressedOffset);
    else
        pControl->tTextPosition = tShift + pControl->tTextOffset;
}

// Shows a control as enabled again: when it has its disabled frame, the pressed or the normal one, and its text in place.
// 0x00000001405FE7B0
static __declspec(noinline) void sub_00000001405FE7B0(Control* pObject)
{
    Control* pThis = pObject;
    Control*& pControl = pThis;
    if (pControl->nCurrentFrame == pControl->nDisabledFrame)
    {
        int nFrame;
        if (const int bHeld = pControl->bPressed && g_0000000141E076A8->group->pActive == pControl)
            nFrame = pControl->nPressedFrame;
        else
            nFrame = pControl->nFrame;
        SetFrame(pControl, nFrame);
    }
    const Color_1405FE710& tTint = pControl->tDisabledTint;
    pControl->tColor = tTint;
    pControl->fAlpha = tTint.a;
}

inline void SetTextPosition(Control* pControl, Point_1405FE710 tPosition)
{
    pControl->tTextPosition = pControl->tTextShift + tPosition;
}

// Shows a control as disabled: its frame and tint, or the normal ones where it has none of its own, and its text in place.
// 0x00000001405FE710
static __declspec(noinline) void sub_00000001405FE710(Control* pControl)
{
    int nFrame;
    if (pControl->nDisabledFrame >= 0)
    {
        nFrame = pControl->nDisabledFrame;
        pControl->nCurrentFrame = nFrame;
    }
    else
    {
        nFrame = pControl->nFrame;
        pControl->nCurrentFrame = nFrame;
    }
    pControl->tColor = pControl->nDisabledFrame >= 0 ? pControl->tDisabledTint : pControl->tNormalTint;
    if (pControl->nDisabledFrame >= 0)
        pControl->fAlpha = pControl->tDisabledTint.a;
    else
        pControl->fAlpha = pControl->tNormalTint.a;
    if (nFrame == pControl->nPressedFrame)
        SetTextPosition(pControl, pControl->tTextOffset + pControl->tPressedOffset);
    else
        SetTextPosition(pControl, pControl->tTextOffset);
}

struct Child_14061A8A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Update();
    char unk0x08[0x48];
    bool bVisible;                          // 0x50
};
struct Pager_14061A8A0
{
    char unk0x000[0x50];
    bool bVisible;                          // 0x050
    Child_14061A8A0** ppChildren;           // 0x058
    unsigned long long nChildren;           // 0x060
    char unk0x068[0x770];
    bool aEnabled[0x10];                    // 0x7D8
    int nPages;                             // 0x7E8
    int nPage;                              // 0x7EC
    char unk0x7F0[0xD8];
    Control* pPrevious;                     // 0x8C8
    Control* pNext;                         // 0x8D0
    char unk0x8D8[0x98];
    bool bWraps;                            // 0x970
    bool bSkipsDisabled;                    // 0x971

    bool HasNext() const
    {
        if (nPage == nPages - 1)
            return false;
        if (!bSkipsDisabled)
            return true;
        for (int i = nPage + 1; i < nPages; ++i)
        {
            if (aEnabled[i])
                return true;
        }
        return false;
    }
    bool HasPrevious() const
    {
        if (nPage == 0)
            return false;
        if (!bSkipsDisabled)
            return true;
        for (int i = nPage - 1; i >= 0; --i)
        {
            if (aEnabled[i])
                return true;
        }
        return false;
    }
};

inline void SetEnabled(Control* pControl, bool bEnabled)
{
    if (bEnabled)
    {
        pControl->inactive = false;
        sub_00000001405FE7B0(pControl);
    }
    else
    {
        pControl->inactive = true;
        sub_00000001405FE710(pControl);
    }
}

// Enables the paging buttons that lead somewhere, then updates every visible child.
// 0x000000014061A8A0
void sub_000000014061A8A0(Pager_14061A8A0* pPager)
{
    if (!pPager->bWraps || pPager->bSkipsDisabled)
    {
        SetEnabled(pPager->pNext, pPager->HasNext());
        SetEnabled(pPager->pPrevious, pPager->HasPrevious());
    }
    if (pPager->bVisible)
    {
        Child_14061A8A0** ppEnd = pPager->ppChildren + pPager->nChildren;
        for (Child_14061A8A0** ppChild = pPager->ppChildren; ppChild != ppEnd; ++ppChild)
        {
            if ((*ppChild)->bVisible)
                (*ppChild)->Update();
        }
    }
}
