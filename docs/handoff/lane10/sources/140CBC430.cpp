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
inline D2UIRectStrc GetRectInlined_140CBC430(const D2UIWidgetStrc* pWidget)
{
    if (pWidget->bFitToParent)
    {
        const D2UIRectStrc tParentRect = pWidget->pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }

    return pWidget->tRect;
}


class Allocator_140CBC430
{
public:
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, int nAlign);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18
void* sub_00000001406732B0(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001406732B0
extern char g_0000000141793D90[];   // 0x0000000141793D90
void sub_0000000140663BF0(void* pBuffer, void* pSource, void* pExtra);   // 0x0000000140663BF0
struct sub_000000014066C040_Panel;
void sub_000000014066BB00(sub_000000014066C040_Panel* pThis);   // 0x000000014066BB00
struct Context_140667470;
struct Node_140667470;
void sub_0000000140667050(Context_140667470* pContext, Node_140667470* pClone);   // 0x0000000140667050

struct Child_140CBC430
{
    virtual void Slot0();
    virtual void Load();                               // +0x08
};

struct Frame_140CBC430 : D2UIWidgetStrc
{
    char _unk0x90[0x108 - 0x90];
    const char* pText;                                 // +0x108
    unsigned long long nTextLength;                    // +0x110
    char _unk0x118[0x130 - 0x118];
    char tFormatted[0x160 - 0x130];                    // +0x130
    Child_140CBC430* pChild;                           // +0x160

    void CreateChild();
};

// How far the child reaches past the frame on each side.
struct Margins_140CBC430
{
    int nLeft;
    int nTop;
    int nRight;
    int nBottom;
};

inline void Surround_140CBC430(D2UIWidgetStrc* pWidget, Margins_140CBC430 tMargins, D2UIPointStrc tSize)
{
    pWidget->tRect.tPosition.nX = -tMargins.nLeft;
    pWidget->tRect.tPosition.nY = -tMargins.nTop;
    pWidget->tRect.tSize.nX = tMargins.nLeft + tMargins.nRight + tSize.nX;
    pWidget->tRect.tSize.nY = tMargins.nTop + tMargins.nBottom + tSize.nY;
}

// Shows the frame's text, makes the child that covers the frame with its margins, and adds it.
// 0x0000000140CBC430
void Frame_140CBC430::CreateChild()
{
    if (nTextLength != 0)
    {
        sub_0000000140663BF0(tFormatted, (void*)pText, 0);
        pFormatted = tFormatted;
        sub_000000014066BB00((sub_000000014066C040_Panel*)this);
    }
    void* pMemory = reinterpret_cast<Allocator_140CBC430*>(g_0000000141A87F18)->Alloc(0x558, 4);
    D2UIWidgetStrc* pNew = pMemory ? (D2UIWidgetStrc*)sub_00000001406732B0(pMemory, g_0000000141793D90, this) : nullptr;
    pChild = (Child_140CBC430*)pNew;
    const D2UIPointStrc tSize = GetRectInlined_140CBC430(this).tSize;
    Surround_140CBC430(pNew, { nLeft, nTop, nRight, nBottom }, tSize);
    pChild->Load();
    sub_0000000140667050((Context_140667470*)this, (Node_140667470*)pChild);
}
