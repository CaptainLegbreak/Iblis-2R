// iblis: std:c++17
// The link knew which registers these two leave alone.
#include "D2R/Allocator.h"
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

struct WidgetType
{
    char unk0x00[0x10];
    WidgetType* pParent;                    // 0x10
};
struct Widget
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Close();                   // +0x38
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual WidgetType* GetType();          // +0x58
    char unk0x08[0x48];
    bool bVisible;                          // 0x050
    char unk0x51[7];
    Widget** ppChildren;                    // 0x058
    unsigned long long nChildren;           // 0x060
    char unk0x68[0x512];
    bool bDisabled;                         // 0x57A
};
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x00000001405F7CC0
unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
struct Event_1401EF7C0
{
    unsigned long long nManager;            // 0x00
    unsigned long long nEvent;              // 0x08
    void* pData;                            // 0x10
    bool bFlag;                             // 0x18
};
struct UI
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_1401EF7C0* pMessage);
    char unk0x08[0xB1];
    bool bGamepad;                          // 0x0B9
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
struct LootFilterNamed;
struct LootFilterString;
bool sub_0000000140119890_SetName(LootFilterNamed* pNamed, const LootFilterString* pName);   // 0x0000000140119890
bool sub_0000000140083750(void* pArg);   // 0x0000000140083750
struct List_0000000140C9BBD0;
void sub_0000000140C9BBD0(List_0000000140C9BBD0* pList);   // 0x0000000140C9BBD0
struct Array;
void sub_000000014025BDC0(Array* self);   // 0x000000014025BDC0
extern void* g_00000001416AFA30[];   // 0x00000001416AFA30
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
struct Handler_1406016E0;
void sub_00000001406016E0(Handler_1406016E0* pThis, int nValue);   // 0x00000001406016E0
struct Overlay_140156960
{
    char unk0x000[0x440];
    Handler_1406016E0* pPages;              // 0x440
};
Widget* sub_0000000140156960();   // 0x0000000140156960

struct Changed_140C70D60
{
    void* pVtbl;                            // 0x00
    void* unk0x08[5];
};
struct TreeNode
{
    TreeNode* pParent;                      // 0x00
    TreeNode* pLeft;                        // 0x08
    TreeNode* pRight;                       // 0x10
    char unk0x18[0x10];
};
struct TypeInfo_140C70D60
{
    char unk0x00[0xA];
    unsigned char bChanged;                 // 0x0A
};
struct Control_140C70D60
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
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Notify(void* const* pEvent);   // +0x78
    char unk0x08[8];
    TypeInfo_140C70D60* pInfo;              // 0x10
};
struct ControlNode : TreeNode
{
    Control_140C70D60 tControl;             // 0x28
};
struct GroupNode : TreeNode
{
    char unk0x28[0x10];
    TypeInfo_140C70D60* pInfo;              // 0x38
    char unk0x40[0x30];
    TreeNode tControls;                     // 0x70
};
struct Command
{
    virtual void Destroy(int nFlags);
};
struct History
{
    unsigned long long unk0x00;
    Command*** pppBlocks;                   // 0x08
    unsigned long long nBlocks;             // 0x10
    unsigned long long nFirst;              // 0x18
    unsigned long long nCount;              // 0x20
};
struct Editor_140C70D60
{
    struct Selection { char unk0x00[0xA8]; void* pRule; }* pSelection;   // 0x00
    void* pFilters;                         // 0x08
    char unk0x10[8];
    TreeNode tGroups;                       // 0x18
    char unk0x40[8];
    unsigned long long nChanged;            // 0x48
    char unk0x50[8];
    History tHistory;                       // 0x58
};
struct Panel_140C70D60
{
    char unk0x000[0x58];
    Widget** ppChildren;                    // 0x058
    unsigned long long nChildren;           // 0x060
    char unk0x068[0xF8];
    void* pItem;                            // 0x160
    Editor_140C70D60* pEditor;              // 0x168
    bool bOverlay;                          // 0x170
    char unk0x171[0x277];
    char* pNameBox;                         // 0x3E8
    Widget* pSave;                          // 0x3F0
    bool bNameChanged;                      // 0x3F8
};

inline void SetDisabled(Widget* pButton, bool bDisabled)
{
    pButton->bDisabled = bDisabled;
    if (bDisabled)
        Known_1405FE710::sub_00000001405FE710((Known_1405FE710::Control*)(pButton));
    else
        Known_1405FE7B0::sub_00000001405FE7B0((Known_1405FE7B0::Control*)(pButton));
}
inline void Send(Event_1401EF7C0* pMessage)
{
    if (g_0000000141E076A8)
        g_0000000141E076A8->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>(&g_0000000141998D18)->Free(pMessage->pData);
}

// A tree's iterator.
struct TreeIterator
{
    TreeNode* pNode;

    __forceinline TreeIterator(TreeNode* pFirst) : pNode(pFirst) {}
    __forceinline TreeIterator& operator++()
    {
        TreeNode* pWalk = pNode;
        if (pWalk->pRight)
        {
            pNode = pWalk->pRight;
            while (pNode->pLeft)
                pNode = pNode->pLeft;
        }
        else
        {
            TreeNode* pParent = pWalk->pParent;
            while (pWalk == pParent->pRight)
            {
                pWalk = pParent;
                pParent = pParent->pParent;
            }
            pNode = pWalk->pRight != pParent ? pParent : pWalk;
        }
        return *this;
    }
};
inline void SendClose(const char* szPanel, unsigned long long nPanel)
{
    const unsigned long long nEvent = sub_000000014005FAB0("losePanel", 0xaf63fe4c86022652ull);
    const unsigned long long nManager = sub_000000014005FAB0("anelManager", 0xaf640d4c86023fcfull);
    Event_1401EF7C0 tEvent;
    tEvent.pData = nullptr;
    tEvent.bFlag = true;
    tEvent.nManager = nManager;
    tEvent.nEvent = nEvent;
    sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), szPanel, nPanel);
    tEvent.bFlag = true;
    Send(&tEvent);
}
inline Command* At(const History& tHistory, unsigned long long n)
{
    return tHistory.pppBlocks[(n >> 3) & (tHistory.nBlocks - 1)][n & 7];
}
inline bool HasChanged(const TypeInfo_140C70D60* pInfo)
{
    return pInfo && pInfo->bChanged;
}

inline bool UI_IsControllerMode()
{
    return g_0000000141DCF25F;
}

// Closes the loot filter editor: keeps the name that was typed, tells every control that changed, and drops the
// editor's changes and its history.
// 0x0000000140C70D60
void sub_0000000140C70D60(Panel_140C70D60* pThis)
{
    if (pThis->bNameChanged && pThis->pNameBox && pThis->pEditor && pThis->pEditor->pSelection)
        sub_0000000140119890_SetName(reinterpret_cast<LootFilterNamed*>(pThis->pEditor->pSelection), reinterpret_cast<const LootFilterString*>(pThis->pNameBox + 0x558));
    pThis->bNameChanged = false;
    if (pThis->pSave)
        SetDisabled(pThis->pSave, false);
    SendClose("LootFilterItemPanel", sizeof("LootFilterItemPanel"));
    if (Editor_140C70D60* pEditor = pThis->pEditor)
    {
        if (pEditor->pSelection && pEditor->pSelection->pRule)
        {
            for (TreeIterator tGroup(pEditor->tGroups.pLeft); tGroup.pNode != &pEditor->tGroups; ++tGroup)
            {
                GroupNode* pEntry = static_cast<GroupNode*>(tGroup.pNode);
                if (!HasChanged(pEntry->pInfo))
                    continue;
                for (TreeIterator tNode(pEntry->tControls.pLeft); tNode.pNode != &pEntry->tControls; ++tNode)
                {
                    Control_140C70D60& tControl = static_cast<ControlNode*>(tNode.pNode)->tControl;
                    const int nChanged = tControl.pInfo ? tControl.pInfo->bChanged : 0;
                    if (nChanged)
                    {
                        Changed_140C70D60 tEvent;
                        tEvent.pVtbl = g_00000001416AFA30;
                        tControl.Notify(&tEvent.pVtbl);
                    }
                }
            }
        }
        sub_0000000140083750(pThis->pEditor->pFilters);
        pEditor = pThis->pEditor;
        pEditor->nChanged = 0;
        sub_0000000140C9BBD0(reinterpret_cast<List_0000000140C9BBD0*>(&pEditor->tGroups));
        sub_000000014025BDC0(reinterpret_cast<Array*>(reinterpret_cast<char*>(pEditor) + 0x40));
        History& tHistory = pEditor->tHistory;
        struct { unsigned long long n; } tAt = { tHistory.nFirst };
        unsigned long long& nNext = tAt.n;
        const unsigned long long nEnd = tHistory.nCount + nNext;
        if (nNext != nEnd)
        for (unsigned long long i = nNext; nNext != nEnd; i = ++nNext)
        {
            Command* pCommand = At(tHistory, i);
            if (pCommand)
                pCommand->Destroy(1);
        }
        tHistory.nFirst = 0;
        tHistory.nCount = 0;
    }
    struct { unsigned char v; } tMode = { g_0000000141DCF25F };
    unsigned char& bController = tMode.v;
    pThis->pItem = nullptr;
    if (bController && pThis->bOverlay)
    {
        Widget* pOverlay = sub_0000000140156960();
        if (pOverlay && reinterpret_cast<Overlay_140156960*>(pOverlay)->pPages)
        {
            sub_00000001406016E0(reinterpret_cast<Overlay_140156960*>(pOverlay)->pPages, 1);
            pThis->bOverlay = false;
        }
    }
    Widget** const ppEnd = pThis->ppChildren + pThis->nChildren;
    for (Widget** ppChild = pThis->ppChildren; ppChild != ppEnd; ++ppChild)
    {
        if ((*ppChild)->bVisible)
            (*ppChild)->Close();
    }
}
