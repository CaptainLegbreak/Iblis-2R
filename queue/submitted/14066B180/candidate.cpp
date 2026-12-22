namespace
{
struct D2UIPointStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04

    D2UIPointStrc() = default;
    D2UIPointStrc(int nNewX, int nNewY) : nX(nNewX), nY(nNewY) {}
};

struct D2UIRectStrc
{
    D2UIPointStrc tPosition;                // 0x00
    D2UIPointStrc tSize;                    // 0x08

    D2UIRectStrc() = default;
    D2UIRectStrc(int nX, int nY, int nWidth, int nHeight) : tPosition(nX, nY), tSize(nWidth, nHeight) {}
};

struct D2UIWidgetStrc
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void SetVisible(bool bVisible);
    virtual void SetEnabled(bool bEnabled);

    char _unk0x08[0x28];                    // 0x08
    D2UIWidgetStrc* pParent;                // 0x30
    char _unk0x38[0x1A];                    // 0x38
    bool bFitToParent;                      // 0x52
    char _unk0x53[0x1D];                    // 0x53
    D2UIRectStrc tRect;                     // 0x70

    D2UIRectStrc GetRectOut() const;
    __forceinline D2UIRectStrc GetRect() const
    {
        if (bFitToParent)
        {
            const D2UIRectStrc tParentRect = pParent->GetRectOut();
            return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
        }

        return tRect;
    }
    void SetPosition(D2UIPointStrc t) { tRect.tPosition.nX = t.nX; tRect.tPosition.nY = t.nY; }
    void SetSize(D2UIPointStrc t) { tRect.tSize.nX = t.nX; tRect.tSize.nY = t.nY; }
    __forceinline int GetX() const { if (bFitToParent) return 0; return tRect.tPosition.nX; }
};

// The body is here because the compiler of the original knew which registers it leaves alone.
// 0x0000000140667940
__declspec(noinline) D2UIRectStrc D2UIWidgetStrc::GetRectOut() const
{
    if (bFitToParent)
    {
        const D2UIRectStrc tParentRect = pParent->GetRectOut();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }

    return tRect;
}
}

extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7

struct TabBar_14066B180 : D2UIWidgetStrc
{
    char unk80[0x4D8];                      // 0x080
    int nTabs;                              // 0x558
    char unk55C[0x844];                     // 0x55C
    bool bShowHints;                        // 0xDA0
    bool bActive;                           // 0xDA1
    char unkDA2[0xA];                       // 0xDA2
    bool bHintsAtEdges;                     // 0xDAC
    char unkDAD[3];                         // 0xDAD
    D2UIPointStrc tLeftHint;                // 0xDB0
    D2UIPointStrc tRightHint;               // 0xDB8
    char unkDC0[8];                         // 0xDC0
    D2UIWidgetStrc* apTabs[24];             // 0xDC8
    bool abTabVisible[16];                  // 0xE88
    D2UIWidgetStrc* pLeftHint;              // 0xE98
    D2UIWidgetStrc* pRightHint;             // 0xEA0

    void UpdateHints();
};

// Places the two controller hints beside the first and last visible tabs, and shows them when there are at least two.
// 0x000000014066B180
void TabBar_14066B180::UpdateHints()
{
    if (!bActive || !bShowHints || !g_0000000141EBE4B7)
        return;

    int nFirst = -1;
    int nLast = -1;
    for (int i = 0; i < nTabs; ++i)
    {
        if (abTabVisible[i])
        {
            if (nFirst == -1)
                nFirst = i;
            nLast = i;
        }
    }

    bool bVisible;
    if (nFirst != -1 && nLast != -1 && nFirst != nLast)
    {
        bVisible = true;
        D2UIWidgetStrc* pFirst = apTabs[nFirst];
        D2UIWidgetStrc* pLast = apTabs[nLast];
        {
            D2UIWidgetStrc* pHint = pLeftHint;
            pHint->SetSize(D2UIPointStrc(0, GetRect().tSize.nY));
        }
        {
            D2UIWidgetStrc* pHint = pRightHint;
            pHint->SetSize(D2UIPointStrc(0, GetRect().tSize.nY));
        }
        if (bHintsAtEdges)
        {
            {
                D2UIWidgetStrc* pHint = pLeftHint;
                pHint->SetPosition(D2UIPointStrc(pFirst->GetX(), 0));
            }
            {
                D2UIWidgetStrc* pHint = pRightHint;
                pHint->SetPosition(D2UIPointStrc(pLast->GetX() + pLast->GetRect().tSize.nX, 0));
            }
        }
        else
        {
            {
                D2UIWidgetStrc* pHint = pLeftHint;
                pHint->SetPosition(tLeftHint);
            }
            {
                D2UIWidgetStrc* pHint = pRightHint;
                pHint->SetPosition(tRightHint);
            }
        }
    }
    else
        bVisible = false;

    pLeftHint->SetVisible(bVisible);
    pLeftHint->SetEnabled(bVisible);
    pRightHint->SetVisible(bVisible);
    pRightHint->SetEnabled(bVisible);
}
