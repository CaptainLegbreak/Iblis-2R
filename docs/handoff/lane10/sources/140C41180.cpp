namespace
{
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
    int nLeft;                                         // +0x38
    int nTop;                                          // +0x3C
    int nRight;                                        // +0x40
    int nBottom;                                       // +0x44
    char _unk0x48[0x0A];
    bool bFitToParent;                                 // +0x52
    char _unk0x53[0x1D];
    D2UIRectStrc tRect;                                // +0x70

    char _unk0x80[0x08];
    void* pFormatted;                                  // +0x88

    D2UIRectStrc GetRect() const;
};
}

// GetRect, as LTCG inlined it into its callers one level deep.
inline D2UIRectStrc GetRectInlined_140C41180(const D2UIWidgetStrc* pWidget)
{
    if (pWidget->bFitToParent)
    {
        const D2UIRectStrc tParentRect = pWidget->pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }

    return pWidget->tRect;
}


class Allocator_140C41180
{
public:
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, int nAlign);
};
extern char g_0000000141998D18[];   // 0x0000000141998D18
void* sub_0000000140603A00(void* pMemory, void* pFirst, void* pSecond);   // 0x0000000140603A00
extern char g_00000001416A6828[];   // 0x00000001416A6828
void sub_00000001405F42B0(void* pBuffer, void* pSource, void* pExtra);   // 0x00000001405F42B0
struct sub_00000001405FC700_Panel;
void sub_00000001405FC1C0(sub_00000001405FC700_Panel* pThis);   // 0x00000001405FC1C0
struct Context_1405F7B30;
struct Node_1405F7B30;
void sub_00000001405F7710(Context_1405F7B30* pContext, Node_1405F7B30* pClone);   // 0x00000001405F7710

struct Child_140C41180
{
    virtual void Slot0();
    virtual void Load();                               // +0x08
};

struct Frame_140C41180 : D2UIWidgetStrc
{
    char _unk0x90[0x108 - 0x90];
    const char* pText;                                 // +0x108
    unsigned long long nTextLength;                    // +0x110
    char _unk0x118[0x130 - 0x118];
    char tFormatted[0x160 - 0x130];                    // +0x130
    Child_140C41180* pChild;                           // +0x160

    void CreateChild();
};

// How far the child reaches past the frame on each side.
struct Margins_140C41180
{
    int nLeft;
    int nTop;
    int nRight;
    int nBottom;
};

inline void Surround_140C41180(D2UIWidgetStrc* pWidget, Margins_140C41180 tMargins, D2UIPointStrc tSize)
{
    pWidget->tRect.tPosition.nX = -tMargins.nLeft;
    pWidget->tRect.tPosition.nY = -tMargins.nTop;
    pWidget->tRect.tSize.nX = tMargins.nLeft + tMargins.nRight + tSize.nX;
    pWidget->tRect.tSize.nY = tMargins.nTop + tMargins.nBottom + tSize.nY;
}

// Shows the frame's text, makes the child that covers the frame with its margins, and adds it.
// 0x0000000140C41180
void Frame_140C41180::CreateChild()
{
    if (nTextLength != 0)
    {
        sub_00000001405F42B0(tFormatted, (void*)pText, 0);
        pFormatted = tFormatted;
        sub_00000001405FC1C0((sub_00000001405FC700_Panel*)this);
    }
    void* pMemory = reinterpret_cast<Allocator_140C41180*>(g_0000000141998D18)->Alloc(0x558, 4);
    D2UIWidgetStrc* pNew = pMemory ? (D2UIWidgetStrc*)sub_0000000140603A00(pMemory, g_00000001416A6828, this) : nullptr;
    pChild = (Child_140C41180*)pNew;
    const D2UIPointStrc tSize = GetRectInlined_140C41180(this).tSize;
    Surround_140C41180(pNew, { nLeft, nTop, nRight, nBottom }, tSize);
    pChild->Load();
    sub_00000001405F7710((Context_1405F7B30*)this, (Node_1405F7B30*)pChild);
}
