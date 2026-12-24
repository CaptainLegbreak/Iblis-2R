// iblis: std:c++17
#include <atomic>
#include <intrin.h>
#include <new>
// The link knew which registers these two leave alone.
#include <cstring>
#include <emmintrin.h>
namespace Known_1405FE710
{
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
    char unk0x000[0x610];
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
}
namespace Known_1405FE7B0
{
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
    char unk0x57A[0x96];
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
}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    __forceinline String_1400357E0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0xF;
        bNotOwned = 1;
        pData[0] = '\0';
    }
    __forceinline String_1400357E0(const char* szText);
    __forceinline String_1400357E0(const char* pText, unsigned long long nLength);
    __forceinline ~String_1400357E0()
    {
        if (!bNotOwned)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
// non-original name: assigns the text to the string at pString.
__forceinline void AssignText(void* pString, const char* pText, unsigned long long nLength)
{
    static_cast<String_1400357E0*>(pString)->assign(pText, nLength);
}
void* sub_0000000140084AD0(void* pThis, const char* szFormat, ...);   // 0x0000000140084AD0
__forceinline String_1400357E0::String_1400357E0(const char* szText)
{
    sub_000000014005CDB0(this, szText, *szText ? strlen(szText) : 0);
}
__forceinline String_1400357E0::String_1400357E0(const char* pText, unsigned long long nLength)
{
    sub_000000014005CDB0(this, pText, nLength);
}
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
const char* sub_0000000140477D70(const StringView* pName);   // 0x0000000140477D70
// iblis: differs the same object under the type this unit uses
inline const char* Localize(const StringView& tKey)
{
    return sub_0000000140477D70(&tKey);
}
struct WidgetType
{
    char unk0x00[0x10];
    WidgetType* pParent;                    // 0x10
};
struct Widget
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Update();                  // +0x10
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Open();                    // +0x30
    virtual void Slot7();
    virtual void Slot8();
    virtual void SetVisible(bool bVisible); // +0x48
    virtual void SetEnabled(bool bEnabled); // +0x50
    virtual WidgetType* GetType();          // +0x58
    char unk0x08[0x48];
    bool bVisible;                          // 0x050
    bool bOpen;                             // 0x051
    char unk0x52[6];
    Widget** ppChildren;                    // 0x058
    unsigned long long nChildren;           // 0x060
    char unk0x68[0x512];
    bool bDisabled;                         // 0x57A
};
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x00000001405F7CC0
WidgetType* sub_00000001406120A0();   // 0x00000001406120A0
WidgetType* sub_000000014060BB50();   // 0x000000014060BB50
Widget* sub_00000001405F7C10(Widget* pObject, const char* szName);   // 0x00000001405F7C10
// iblis: differs the same object under the type this unit uses
void sub_000000014060C1B0(Widget* pObject, unsigned char nMode);   // 0x000000014060C1B0
// iblis: differs the same object under the type this unit uses
struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
Widget* sub_0000000140620140(UI* pUI, const char* szName);   // 0x0000000140620140
inline Widget* UI_GetPanel(const char* szName)
{
    return g_0000000141E076A8 ? sub_0000000140620140(g_0000000141E076A8, szName) : nullptr;
}
// A text of up to 1023 characters.
struct Block_14047E700
{
    char* pData;                            // 0x000
    unsigned long long nSize;               // 0x008
    long long nCapacity;                    // 0x010: negative while the storage is not owned
    char aBuffer[0x400];                    // 0x018

    Block_14047E700(const Block_14047E700& other);   // 0x000000014047E700
    __forceinline ~Block_14047E700()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
// The same text, moved into a callable.
struct Block_14047F4B0
{
    char* pData;                            // 0x000
    unsigned long long nSize;               // 0x008
    long long nCapacity;                    // 0x010
    char aBuffer[0x400];                    // 0x018

    Block_14047F4B0(const Block_14047E700& other);   // 0x000000014047F4B0
    ~Block_14047F4B0();
};
struct Reply
{
    Block_14047E700 tText;                  // 0x000
    bool bFirst;                            // 0x418
    bool bSecond;                           // 0x419
};
struct SharedReply
{
    virtual void Destroy(unsigned int nFlags);
    char unk0x08[0x20];
    short nRefs;                            // 0x028
    // Atomic: the game writes it with a locked instruction at 0x1407C173E (xchg byte ptr [reply+0x2A], in 0x140750DD0), which
    // releases the same object through the count at 0x28.
    std::atomic<unsigned char> nState;      // 0x02A
    char unk0x2B[0x15];
    Reply tReply;                           // 0x040
};
struct Pools
{
    char unk0x000[0x1A8];
    IAllocator_415AEB00 tAllocator;         // 0x1A8
};
Pools* sub_0000000140750C80();   // 0x0000000140750C80
extern "C" short _InterlockedExchangeAdd16(short volatile* pAddend, short nValue);
#pragma intrinsic(_InterlockedExchangeAdd16)
struct Finished
{
    unsigned char nState;                   // 0x00
    Reply tReply;                           // 0x08

    Finished(unsigned char n, const Reply& t) : nState(n), tReply(t) {}
};
struct MovedReply
{
    Block_14047F4B0 tText;                  // 0x000
    bool bFirst;                            // 0x418
    bool bSecond;                           // 0x419

    MovedReply(Reply& t) : tText(t.tText), bFirst(t.bFirst), bSecond(t.bSecond) {}
};
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416B17C8[];   // 0x00000001416B17C8
struct CallableBase
{
    void** pVtbl;                           // 0x00

    CallableBase() : pVtbl(g_000000014162B7F8) {}
};
struct Callable : CallableBase
{
    unsigned char nState;                   // 0x08
    MovedReply tReply;                      // 0x10

    Callable(Finished&& t) : nState(t.nState), tReply(t.tReply) { pVtbl = g_00000001416B17C8; }
};
struct Callback_140486F20
{
    unsigned long long aWords[5];

    template <class T> Callback_140486F20(T t)
    {
        aWords[0] = 1;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
            (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
        void* pMemory = pfnAlloc(pAllocator, sizeof(Callable), 16);
        if (pMemory != this)
            aWords[0] = (unsigned long long)pMemory | 1;
        new (pMemory) Callable(static_cast<T&&>(t));
    }
    Callback_140486F20(const Callback_140486F20& t);
    ~Callback_140486F20();
};
void sub_00000001405E6920(Callback_140486F20 tCallback);   // 0x00000001405E6920
struct EditBox_140CC15A0
{
    char unk0x000[0x558];
    String_1400357E0 tText;                 // 0x558
};
struct Panel_140CC15A0
{
    char unk0x000[0x168];
    Widget* pConfirm;                       // 0x168
    char unk0x170[0x18];
    Widget* pLoading;                       // 0x188
    char unk0x190[8];
    bool bRefresh;                          // 0x198
    bool bUpsell;                           // 0x199
    char unk0x19A[0x5E];
    char* pVideo;                           // 0x1F8
    SharedReply* pReply;                    // 0x200
};
bool sub_0000000140583A50();   // 0x0000000140583A50
extern unsigned int g_0000000141D27930;   // 0x0000000141D27930
// iblis: differs only its first count is read here
extern void* g_0000000141D37570;   // 0x0000000141D37570
extern int g_0000000141E0CEE8;   // 0x0000000141E0CEE8
extern unsigned long long g_0000000141C34A08;   // 0x0000000141C34A08
// iblis: differs the length of a text
extern String_1400357E0 g_0000000141C34980;   // 0x0000000141C34980
// iblis: differs a text
bool sub_000000014047D950(const char* szName);   // 0x000000014047D950
extern int g_0000000141C814A4;   // 0x0000000141C814A4
struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
bool sub_0000000140BA7B60(void* pThis, int nKind);   // 0x0000000140BA7B60
// iblis: differs the same object under the type this unit uses
void sub_00000001405E59C0();   // 0x00000001405E59C0
// iblis: differs the same object under the type this unit uses
void sub_00000001404956A0();   // 0x00000001404956A0
void sub_0000000140CC31C0(Panel_140CC15A0* pThis);   // 0x0000000140CC31C0
bool sub_0000000140CC08C0();   // 0x0000000140CC08C0
void sub_0000000140CC57A0(Widget* pThis);   // 0x0000000140CC57A0

inline Widget* UI_CastWidget(Widget* pWidget, WidgetType* (*pfnType)())
{
    if (pWidget)
    {
        WidgetType* pWanted = pfnType();
        for (WidgetType* pType = pWidget->GetType(); pType; pType = pType->pParent)
        {
            if (pType == pWanted)
                return pWidget;
        }
    }
    return nullptr;
}

inline void SetDisabled(Widget* pButton, bool bDisabled)
{
    pButton->bDisabled = bDisabled;
    if (bDisabled)
        Known_1405FE710::sub_00000001405FE710((Known_1405FE710::Control*)(pButton));
    else
        Known_1405FE7B0::sub_00000001405FE7B0((Known_1405FE7B0::Control*)(pButton));
}

inline void UpdateChildren(Widget* pThis)
{
    if (!pThis->bVisible)
        return;
    Widget** const ppEnd = pThis->ppChildren + pThis->nChildren;
    for (Widget** ppChild = pThis->ppChildren; ppChild != ppEnd; ++ppChild)
    {
        if ((*ppChild)->bVisible)
            (*ppChild)->Update();
    }
}

inline void CopyText(String_1400357E0& tTo, const String_1400357E0& tFrom)
{
    if (&tTo != &tFrom)
        AssignText(&tTo, tFrom.pData, tFrom.nSize);
}
inline bool IsIdle()
{
    return !g_0000000141D37570;
}
inline bool IsModalOpen()
{
    Widget* pModal = UI_GetPanel("DismissableModal");
    Widget* pBlocking = UI_GetPanel("BlockingPanel");
    return (pBlocking && pBlocking->bOpen) || (pModal && pModal->bOpen);
}
inline void Release(SharedReply*& pReply)
{
    SharedReply* pOld = pReply;
    if (pOld && _InterlockedExchangeAdd16(&pOld->nRefs, -1) == 1)
    {
        pOld->Destroy(0);
        sub_0000000140750C80()->tAllocator.Free(pOld);
    }
    pReply = nullptr;
}

inline bool IsReady(const Panel_140CC15A0* pThis)
{
    if (!pThis->pLoading || !pThis->pLoading->bOpen)
        return false;
    if (!sub_0000000140583A50() || g_0000000141D27930 <= 1)
        return false;
    return IsIdle();
}

// Keeps the character creation panel up to date: the loading screen, the name that was typed, the server's answer and
// the ladder option.
// 0x0000000140CC15A0
void sub_0000000140CC15A0(Panel_140CC15A0* pThis)
{
    Widget* pRoot = reinterpret_cast<Widget*>(pThis);
    if (IsReady(pThis))
    {
        Widget* pLoading = pThis->pLoading;
        g_0000000141E0CEE8 = 0;
        pLoading->SetVisible(false);
        pThis->pLoading->SetEnabled(false);
        if (Widget* pInput = sub_00000001405F7C10(pRoot, "InputContainer"))
        {
            pInput->SetVisible(true);
            pInput->SetEnabled(true);
            pInput->Open();
        }
    }
    EditBox_140CC15A0* pText = reinterpret_cast<EditBox_140CC15A0*>(UI_CastWidget(UI_FindDescendantByName(pRoot, "InputText"), sub_00000001406120A0));
    if (static_cast<int>(pText->tText.nSize) > 0 && !pThis->bUpsell && g_0000000141C34A08 && sub_000000014047D950(pText->tText.pData))
        SetDisabled(pThis->pConfirm, false);
    else
        SetDisabled(pThis->pConfirm, true);
    CopyText(g_0000000141C34980, pText->tText);
    const bool bModal = IsModalOpen();
    if (g_0000000141C814A4 == 1 && !sub_0000000140BA7B60(reinterpret_cast<char*>(sub_0000000140B8B7B0()) + 0x545490, 1) && !bModal)
        sub_00000001405E59C0();
    sub_00000001404956A0();
    if (pThis->pVideo)
        pThis->pVideo[0x13F0] = true;
    if (pThis->pReply && pThis->pReply->nState.load(std::memory_order_acquire))
    {
        const unsigned char nState = pThis->pReply->nState.load(std::memory_order_acquire);
        Reply tReply(pThis->pReply->tReply);
        if (nState == 1 && tReply.bFirst && !tReply.bSecond)
            sub_0000000140CC31C0(pThis);
        else
            sub_00000001405E6920(Finished(nState, tReply));
        Release(pThis->pReply);
    }
    if (Widget* pInput = sub_00000001405F7C10(pRoot, "InputContainer"))
    {
        if (Widget* pLadder = UI_CastWidget(sub_00000001405F7C10(pInput, "LadderToggle"), sub_000000014060BB50))
        {
            if (!sub_0000000140CC08C0())
            {
                sub_000000014060C1B0(pLadder, 0);
                SetDisabled(pLadder, true);
            }
            else if (pLadder->bDisabled)
                SetDisabled(pLadder, false);
        }
    }
    if (pThis->bRefresh)
    {
        sub_0000000140CC57A0(pRoot);
        pThis->bRefresh = false;
    }
    UpdateChildren(pRoot);
}
