struct WidgetType {
    unsigned char reserved[16];
    WidgetType* parent;
};
struct Widget {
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
struct D2Object140CB0CD0Strc;
struct Entry_00000001405F7C10;
struct Object_00000001405F7C10;
Entry_00000001405F7C10* UI_FindDescendantByName(Object_00000001405F7C10* pObject, const char* szName);   // 0x00000001405F7C10
WidgetType* sub_00000001406063D0(); // 0x1406063D0
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.

union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860;   // 0x0000000141C2D860

// Inlined across files (LTCG).
inline unsigned long long TIME_GetNanoseconds()
{
    _LARGE_INTEGER tCounter;
    QueryPerformanceCounter(&tCounter);
    const unsigned long long nCounter = tCounter.QuadPart;
    const unsigned long long nFrequency = g_0000000141C2D860();
    const unsigned long long nWhole = nCounter / nFrequency;
    const unsigned long long nPart = nCounter % nFrequency;
    return nWhole * 1000000000 + nPart * 1000000000 / nFrequency;
}

// Finds a descendant by name and returns it only if it is of the text type.
template <WidgetType* (*pfnType)()>
static inline Widget* FindTyped_140C844E0(Widget* pRoot, const char* szName)
{
    Widget* pChild = static_cast<Widget*>(((void*)UI_FindDescendantByName((Object_00000001405F7C10*)(reinterpret_cast<D2Object140CB0CD0Strc*>(pRoot)), szName)));
    if (pChild)
    {
        WidgetType* pExpected = pfnType();
        for (WidgetType* pType = pChild->type(); pType; pType = pType->parent)
        {
            if (pType == pExpected)
                return pChild;
        }
    }
    return nullptr;
}

struct Panel_140C844E0 : Widget
{
    unsigned char pad008[0x198 - 0x8];
    Widget* pNameText;                      // 0x198
    Widget* pDesecratedText;                // 0x1A0
    unsigned long long nOpenTime;           // 0x1A8
};

// Looks up the panel's name and desecrated texts and stamps the time it opened.
// 0x0000000140C844E0
void sub_0000000140C844E0(Panel_140C844E0* pThis)
{
    pThis->pNameText = FindTyped_140C844E0<sub_00000001406063D0>(pThis, "NameText");
    pThis->pDesecratedText = FindTyped_140C844E0<sub_00000001406063D0>(pThis, "DesecratedText");
    pThis->nOpenTime = TIME_GetNanoseconds();
}
