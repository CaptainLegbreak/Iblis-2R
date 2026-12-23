typedef unsigned long long uint64;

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
    char _unk0x00[0x08];
    const char* szName;                                // +0x08
    char _unk0x10[0x20];
    D2UIWidgetStrc* pParent;                           // +0x30
    char _unk0x38[0x48];
    float fScale;                                      // +0x80
    char _unk0x84[0xE5];
    bool bCloseOnOutside;                              // +0x169

    __declspec(noalias) D2UIPointStrc PositionPhysical_140D096B0() const;   // 0x0000000140667CC0
    __declspec(noalias) D2UIPointStrc sub_00000001401891A0() const;   // 0x00000001401891A0
    __declspec(noalias) D2UIRectStrc GetChildrenRect() const;   // 0x0000000140667990
};

struct Widget;
struct sub_0000000140189160_Node;
__declspec(noalias) float sub_0000000140189160(sub_0000000140189160_Node*); // 0x140189160
void sub_00000001406678E0(Widget* panel, void* event);   // 0x00000001406678E0

unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0

static __forceinline unsigned long long HashName(const char* szName)
{
    return sub_00000001400649B0(szName + 1, (0xcbf29ce484222325ull ^ (unsigned char)*szName) * 0x100000001b3ull);
}

extern "C" unsigned long long strlen(const char* pString);
#pragma intrinsic(strlen)

struct Heap_140675550
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18

struct Event_140675550
{
    unsigned long long nTarget;
    unsigned long long nAction;
    void* pData = nullptr;
    bool bEnabled = true;

    Event_140675550(unsigned long long nTargetName, unsigned long long nActionName) : nTarget(nTargetName), nAction(nActionName) {}
};

struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0

struct Focus_140675550
{
    char pad000[0x190];
    void* pHovered;                         // 0x190
};

struct UI
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140675550* pEvent);
    char pad008[0xB8 - 0x08];
    bool pending;                           // 0x0B8
    char pad0B9[0xD0 - 0xB9];
    Focus_140675550* group;                 // 0x0D0
    bool bD8;                               // 0x0D8
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

struct Input_140675550
{
    int nUnk00;                             // 0x00
    int nX;                                 // 0x04
    int nY;                                 // 0x08
    int nUnk0C;                             // 0x0C
    int nKey;                               // 0x10
    char nUnk14;                            // 0x14
    bool bRepeat;                           // 0x15
};

struct Message_140675550
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nAction;             // 0x08
    Input_140675550* pData;                 // 0x10
};

inline float GetScale(const D2UIWidgetStrc* pWidget)
{
    return (pWidget->pParent ? sub_0000000140189160((sub_0000000140189160_Node*)pWidget->pParent) : 1.0f) * pWidget->fScale;
}

// The widget's rectangle on the screen; a widget without a size of its own takes its children's.
inline D2UIRectStrc GetScreenRect(const D2UIWidgetStrc* pWidget)
{
    D2UIPointStrc tPos;
    tPos = pWidget->PositionPhysical_140D096B0();
    D2UIPointStrc tSize;
    tSize = pWidget->sub_00000001401891A0();
    D2UIRectStrc tRect(tPos.nX, tPos.nY, tSize.nX, tSize.nY);
    if (tSize.nX == 0 && tSize.nY == 0)
    {
        const D2UIRectStrc tChildren = pWidget->GetChildrenRect();
        const float fScale = GetScale(pWidget);
        tRect.tSize.nX = (int)(tChildren.tSize.nX * fScale);
        tRect.tSize.nY = (int)(tChildren.tSize.nY * fScale);
        tRect.tPosition.nX = tPos.nX + (int)(tChildren.tPosition.nX * fScale);
        tRect.tPosition.nY = tPos.nY + (int)(tChildren.tPosition.nY * fScale);
    }
    return tRect;
}

inline bool IsOutside(const D2UIRectStrc& tRect, int nX, int nY)
{
    return nX < tRect.tPosition.nX || nY < tRect.tPosition.nY
        || nX >= tRect.tPosition.nX + tRect.tSize.nX || nY >= tRect.tPosition.nY + tRect.tSize.nY;
}

inline void ClosePanel(const D2UIWidgetStrc* pWidget, UI*& pUI)
{
    const unsigned long long nAction = HashName("ClosePanel");
    const unsigned long long nTarget = HashName("PanelManager");
    Event_140675550 tEvent(nTarget, nAction);
    const char* szName = pWidget->szName;
    if (szName)
    {
        sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), szName, strlen(szName) + 1);
        pUI = g_0000000141EF6910;
    }
    tEvent.bEnabled = true;
    if (pUI)
    {
        pUI->Send(&tEvent);
        pUI = g_0000000141EF6910;
    }
    if (tEvent.pData)
    {
        reinterpret_cast<Heap_140675550*>(g_0000000141A87F18)->Free(tEvent.pData);
        pUI = g_0000000141EF6910;
    }
}

// Closes the panel on escape, the controller's close button, a press outside of it or a change of the display or
// input mode; everything else goes to the children.
// 0x0000000140675550
void sub_0000000140675550(D2UIWidgetStrc* pThis, Message_140675550* pMessage)
{
    UI* pUI;
    if (pThis->bCloseOnOutside)
    {
        const uint64 nInput = HashName("InputMessage");
        pUI = g_0000000141EF6910;
        if (pMessage->nTarget == nInput)
        {
            Input_140675550* pData = pMessage->pData;
            switch (pMessage->nAction)
            {
            case 0x0c6c9a21286af9d8ull:
                if (pData->nKey == 0x1B && !pData->bRepeat)
                    goto Close;
                break;
            case 0x1e439768f7dd4594ull:
                switch (pData->nKey)
                {
                case 0:
                    if (!pUI->group->pHovered)
                        goto Close;
                    break;
                case 5:
                case 6:
                    goto Handled;
                case 0x17:
                    goto Close;
                }
                break;
            case 0xbdf8daff2e44666full:
            {
                const D2UIPointStrc tPos = pThis->PositionPhysical_140D096B0();
                const D2UIPointStrc tSize = pThis->sub_00000001401891A0();
                D2UIRectStrc tRect(tPos.nX, tPos.nY, tSize.nX, tSize.nY);
                if (tSize.nX == 0 && tSize.nY == 0)
                {
                    const D2UIRectStrc tChildren = pThis->GetChildrenRect();
                    const float fScale = GetScale(pThis);
                    tRect.tSize.nX = (int)(tChildren.tSize.nX * fScale);
                    tRect.tSize.nY = (int)(tChildren.tSize.nY * fScale);
                    tRect.tPosition.nX = tPos.nX + (int)(tChildren.tPosition.nX * fScale);
                    tRect.tPosition.nY = tPos.nY + (int)(tChildren.tPosition.nY * fScale);
                }
                if (IsOutside(tRect, pData->nX, pData->nY))
                    goto Close;
            }
                break;
            }
        }
        else if (!pUI || pUI->bD8)
        {
            if (pMessage->nTarget == HashName("SystemMessage"))
            {
                const uint64 nRendering = HashName("RenderingToHDChanged");
                const uint64 nAction = pMessage->nAction;
                if (nAction == nRendering || nAction == HashName("InputMethodChanged"))
                    goto Close;
            }
        }
    }
    sub_00000001406678E0((Widget*)pThis, pMessage);
    return;
Close:
    ClosePanel(pThis, pUI);
Handled:
    if (pUI)
        pUI->pending = true;
}
