#include <cstring>

struct D2UIPointStrc
{
    int nX;
    int nY;
    D2UIPointStrc() = default;
    D2UIPointStrc(int x, int y) : nX(x), nY(y) {}
};

struct D2UIWidgetStrc
{
    D2UIPointStrc sub_00000001401891A0() const;   // 0x00000001401891A0
};

struct Point
{
    int x;
    int y;
};
struct Widget_140667CC0;
Point* sub_0000000140667CC0(Widget_140667CC0* pWidget, Point* pResult);   // 0x0000000140667CC0

struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

const char* sub_00000001404C3C50(const StringView* pName);   // 0x00000001404C3C50
void sub_000000014005CDA0(void* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct String_140088E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18
};

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Widget
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Refresh();                 // +0x10
    char pad008[0x50 - 0x08];
    bool active;                            // 0x50
    bool visible;                           // 0x51
};

struct Child_140D0FD30
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Update();                  // +0x10
    char pad008[0x50 - 0x08];
    bool active;                            // 0x50
};

struct Group_140D0FD30
{
    char pad000[0x190];
    Widget* pWidget;                        // 0x190
};

struct UI
{
    char pad000[0xb9];
    bool bEnabled;                          // 0xb9
    char pad0BA[0xd0 - 0xba];
    Group_140D0FD30* group;                 // 0xd0
};
extern UI* g_0000000141EF6910;              // 0x0000000141EF6910
extern float g_0000000141EDE590;            // 0x0000000141EDE590
extern unsigned char g_0000000141EBE4B7;    // 0x0000000141EBE4B7

struct Owner_140D0FD30
{
    char pad000[0x50];
    bool bChildren;                         // 0x50
    char pad051[0x58 - 0x51];
    Child_140D0FD30** ppChildren;           // 0x58
    unsigned long long nChildren;           // 0x60
    char pad068[0x168 - 0x68];
    Widget* pWidget0;                       // 0x168
    Widget* pWidget1;                       // 0x170
    char pad178[0x1a0 - 0x178];
    bool bAcceptAll;                        // 0x1a0
};

Widget* sub_0000000140D12120();   // 0x0000000140D12120
void sub_0000000140CF3A20(Widget* pRoot, bool bEnable);   // 0x0000000140CF3A20
void* sub_000000014018B0C0();   // 0x000000014018B0C0
void sub_0000000140667E10(Widget* pWidget, Point* pPosition);   // 0x0000000140667E10
void sub_0000000140670C80(void* pWidget, int nValue, const StringView* pName);   // 0x0000000140670C80
void sub_0000000140670F90(void* pWidget, int nValue);   // 0x0000000140670F90

static inline bool IsUIEnabled()
{
    if (g_0000000141EF6910)
        return g_0000000141EF6910->bEnabled;
    return g_0000000141EDE590 > 0.0f;
}

// Refreshes the controller settings panel and centers its first two widgets on the active one.
// 0x0000000140D0FD30
void sub_0000000140D0FD30(Owner_140D0FD30* pThis)
{
    if (IsUIEnabled() || !pThis->pWidget0->visible)
    {
        Widget* pSettings = sub_0000000140D12120();
        if (pSettings && pSettings != (Widget*)pThis)
            sub_0000000140CF3A20(pSettings, pThis->bAcceptAll);
    }
    else
    {
        Widget* pActive = g_0000000141EF6910->group->pWidget;
        if (pActive)
        {
            Point tPosition;
            sub_0000000140667CC0((Widget_140667CC0*)pActive, &tPosition);
            D2UIPointStrc tActiveSize = ((D2UIWidgetStrc*)pActive)->sub_00000001401891A0();
            const unsigned long long nActivePacked = *reinterpret_cast<const unsigned long long*>(&tActiveSize);
            const int nWidgetHalf = ((D2UIWidgetStrc*)pThis->pWidget0)->sub_00000001401891A0().nY / 2;
            const int nY = tPosition.y + static_cast<int>(nActivePacked >> 32) / 2 - nWidgetHalf;

            Point tWidgetPosition;
            sub_0000000140667CC0((Widget_140667CC0*)pThis->pWidget0, &tWidgetPosition);
            tPosition.y = nY;
            tPosition.x = tWidgetPosition.x;
            sub_0000000140667E10(pThis->pWidget0, &tPosition);

            sub_0000000140667CC0((Widget_140667CC0*)pThis->pWidget1, &tWidgetPosition);
            tPosition.y = nY;
            tPosition.x = tWidgetPosition.x;
            sub_0000000140667E10(pThis->pWidget1, &tPosition);
        }
    }

    if (g_0000000141EBE4B7)
    {
        Widget* pSettings = sub_0000000140D12120();
        if (pSettings)
        {
            Widget* pTarget = nullptr;
            if (void* pOverlay = sub_000000014018B0C0())
                pTarget = *(Widget**)((char*)pOverlay + 0x440);
            if (!pTarget)
                pTarget = *(Widget**)((char*)pSettings + 0x178);
            if (pTarget)
            {
                if (pThis->bAcceptAll)
                {
                    StringView tKey = { "ControllerSettingsAcceptAll", 0x1b };
                    const char* pText = sub_00000001404C3C50(&tKey);
                    const unsigned long long nLength = strlen(pText);
                    String_140088E90 tName;
                    sub_000000014005CDA0((void*)&tName, pText, nLength);
                    sub_0000000140670C80(pTarget, 1, (const StringView*)&tName);
                    if (!tName.bLocal)
                    {
                        char* pData = tName.pData;
                        sub_0000000140BB4BD0()->Free(pData);
                    }
                }
                else
                {
                    sub_0000000140670F90(pTarget, 1);
                }
            }
        }
    }

    if (pThis->bChildren)
    {
        Child_140D0FD30** pp = pThis->ppChildren;
        Child_140D0FD30** ppEnd = pp + pThis->nChildren;
        while (pp != ppEnd)
        {
            Child_140D0FD30* pChild = *pp;
            if (pChild->active)
                pChild->Update();
            ++pp;
        }
    }
}
