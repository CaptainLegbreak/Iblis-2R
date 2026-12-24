// non-original: local linkage exposes the verified GetRect register contract (LTCG keeps r9 live across it).
namespace {
struct D2UIPointStrc
{
    int nX;                                            // +0x00
    int nY;                                            // +0x04
    D2UIPointStrc() = default;
    D2UIPointStrc(int nNewX, int nNewY) : nX(nNewX), nY(nNewY) {}
};
struct D2UIRectStrc
{
    D2UIPointStrc tPosition;                           // +0x00
    D2UIPointStrc tSize;                               // +0x08
    D2UIRectStrc() = default;
    D2UIRectStrc(int nX, int nY, int nWidth, int nHeight) : tPosition(nX, nY), tSize(nWidth, nHeight) {}
};
struct D2UIWidgetStrc
{
    char _unk0x00[0x30];
    D2UIWidgetStrc* pParent;                           // +0x30
    char _unk0x38[0x1A];
    bool bFitToParent;                                 // +0x52
    char _unk0x53[0x1D];
    D2UIRectStrc tRect;                                // +0x70
    __declspec(noinline)
    D2UIRectStrc GetRect() const;                      // 0x0000000140667940
};
__declspec(noinline)
// 0x0000000140667940
D2UIRectStrc D2UIWidgetStrc::GetRect() const
{
    if (bFitToParent)
    {
        const D2UIRectStrc tParentRect = pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }

    return tRect;
}
inline D2UIRectStrc Rect_140D0DF50(const D2UIWidgetStrc* p)
{
    if (p->bFitToParent)
    {
        const D2UIRectStrc tParent = p->pParent->GetRect();
        return D2UIRectStrc(0, 0, tParent.tSize.nX, tParent.tSize.nY);
    }
    return p->tRect;
}

}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140BC5040
{
    char* pData;
    unsigned long long nSize;
    long long nCapacity;
    char aBuffer[0x10];
    ~String_140BC5040()
    {
        if (!(nCapacity & 0x8000000000000000ll))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};
String_140BC5040 sub_0000000140BC5040(int nValue);   // 0x0000000140BC5040
struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};
struct Panel_1406770C0;
inline void SetText_140D0DF50(void* pString, const String_140BC5040& tText)
{
    ((String_140035890*)pString)->assign(tText.pData, tText.nSize);
}
void sub_0000000140676EB0(D2UIWidgetStrc* pWidget);   // 0x0000000140676EB0

struct Label_140D0DF50
{
    char aUnknown00[0x88];
    char tText[0x20];                       // 0x88
    void sub_00000001406770C0();            // 0x00000001406770C0
};
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7

struct Source_140D0DF50
{
    char aUnknown000[0x5C4];
    int nValue;                             // 0x5C4
};
struct Target_140D0DF50
{
    char aUnknown00[0x78];
    int nX;                                 // 0x78
};

// Shows the source's value in the label and, when enabled, lines the target up after the label.
struct Counter_140D0DF50
{
    char aUnknown000[0x1E0];
    Source_140D0DF50* pSource;              // 0x1E0
    D2UIWidgetStrc* pLabel;                 // 0x1E8
    char aUnknown1F0[8];
    Target_140D0DF50* pTarget;              // 0x1F8
    int nSpacing;                           // 0x200
    void Refresh();
};

// 0x0000000140D0DF50
void Counter_140D0DF50::Refresh()
{
    if (!pLabel)
        return;
    {
        Label_140D0DF50* pText = (Label_140D0DF50*)pLabel;
        SetText_140D0DF50(pText->tText, sub_0000000140BC5040(pSource->nValue)), pText->sub_00000001406770C0();
    }
    if (pTarget && g_0000000141EBE4B7)
    {
        sub_0000000140676EB0(pLabel);
        const D2UIWidgetStrc* pWidget = pLabel;
        Target_140D0DF50* const pDst = pTarget;
        const D2UIRectStrc tRect = Rect_140D0DF50(pWidget);
        pDst->nX = nSpacing + tRect.tSize.nX;
    }
}
