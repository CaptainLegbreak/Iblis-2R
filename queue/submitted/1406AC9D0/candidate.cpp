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
    char _unk0x38[0x1A];
    bool bFitToParent;                                 // +0x52
    char _unk0x53[0x1D];
    D2UIRectStrc tRect;                                // +0x70

    D2UIRectStrc GetRect() const;
    void SetSize(D2UIPointStrc t) { tRect.tSize.nX = t.nX; tRect.tSize.nY = t.nY; }
};

// The verified rectangle getter, kept in this unit so the compiler knows which registers it leaves alone, as LTCG
// did: a fitToParent widget has its parent's size at the origin, any other one its own position and size.
// 0x0000000140667940
__declspec(noinline) D2UIRectStrc D2UIWidgetStrc::GetRect() const
{
    if (bFitToParent)
    {
        const D2UIRectStrc tParentRect = pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }

    return tRect;
}
}

__forceinline D2UIRectStrc InlineRect_1406AC9D0(const D2UIWidgetStrc* p)
{
    if (p->bFitToParent)
    {
        const D2UIRectStrc tParentRect = p->pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }
    return p->tRect;
}

struct WidgetType
{
    unsigned char reserved[16];
    WidgetType* parent;
};
struct Widget
{
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual void slot8() = 0;
    virtual void slot9() = 0;
    virtual void slot10() = 0;
    virtual WidgetType* type() = 0;
};
Widget* UI_FindDescendantByName(Widget* root, const char* name);   // 0x0000000140667600
// iblis: differs This caller compares the returned type pointer with each widget ancestor.
WidgetType* sub_000000014066BE80();   // 0x000000014066BE80

struct sub_000000014066C040_Panel;
struct String_140035890;
struct Param2_140069E00
{
    unsigned long long value;
};
String_140035890* sub_0000000140069E00(String_140035890* pString, const char* pText, Param2_140069E00 nCount);   // 0x0000000140069E00
void sub_0000000140663BF0(void* pBuffer, void* pSource, void* pExtra);   // 0x0000000140663BF0
void sub_000000014066BB00(sub_000000014066C040_Panel* pThis);   // 0x000000014066BB00

struct Image_1406AC9D0
{
    char unk0x00[0x88];
    void* pActiveBuffer;                    // 0x88
    char unk0x90[0x108 - 0x90];
    char aSource[0x130 - 0x108];            // 0x108
    char aBuffer[0x40];                     // 0x130
};
struct Path_1406AC9D0
{
    char* pText;                            // 0x00
    unsigned long long nLength;             // 0x08
};
struct Self_1406AC9D0
{
    void* pVtbl;                            // 0x00
    Path_1406AC9D0* pPath;                  // 0x08
};

// Points the "Image" child of the widget at this path's picture and gives the widget the image's size.
// 0x00000001406AC9D0
void sub_00000001406AC9D0(Self_1406AC9D0* pSelf, Widget** ppWidget)
{
    Widget* pWidget = *ppWidget;
    Widget* pChild = UI_FindDescendantByName(pWidget, "Image");
    if (!pChild)
        return;
    WidgetType* pExpected = sub_000000014066BE80();
    for (WidgetType* pType = pChild->type(); pType; pType = pType->parent)
    {
        if (pType == pExpected)
        {
            Image_1406AC9D0* pImage = (Image_1406AC9D0*)pChild;
            Path_1406AC9D0* pPath = pSelf->pPath;
            sub_0000000140069E00((String_140035890*)pImage->aSource, pPath->pText, { pPath->nLength });
            sub_0000000140663BF0(pImage->aBuffer, pPath->pText, 0);
            pImage->pActiveBuffer = pImage->aBuffer;
            sub_000000014066BB00((sub_000000014066C040_Panel*)pImage);
            const D2UIRectStrc tRect = InlineRect_1406AC9D0((const D2UIWidgetStrc*)pImage);
            ((D2UIWidgetStrc*)pWidget)->SetSize(tRect.tSize);
            return;
        }
    }
}
