extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct Slot_00000001415222E0
{
    char aData[0x1C8];
};
void sub_0000000140135760();   // 0x0000000140135760
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415222E0();   // 0x00000001415222E0
extern Slot_00000001415222E0 g_0000000141E9ACD0[];   // 0x0000000141E9ACD0

struct Initializer_0000000140C83C60
{
    Initializer_0000000140C83C60()
    {
        sub_0000000140135760();
        atexit(sub_00000001415222E0);
    }
};

struct Data_1401D8B30;
struct Flag_1400932B0
{
    char unk0x00[0x10];
    Data_1401D8B30** pValue;                    // 0x10
};
struct Node_1400932B0
{
    Node_1400932B0* pNext;                      // 0x00
    unsigned long long nKey;                    // 0x08
    Flag_1400932B0* pEntry;                     // 0x10
};
struct Map_1400932B0
{
    unsigned long long nBuckets;                // 0x00
    Node_1400932B0** pBuckets;                  // 0x08

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    Node_1400932B0* Find(unsigned long long nKey) const
    {
        if (!pBuckets)
            return 0;
        Node_1400932B0** ppSlot = &pBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_1400932B0* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};
extern void* g_0000000141E076B0;   // 0x0000000141E076B0

struct Widget
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void OnActivate();              // +0x30
    virtual void Slot7();
    virtual void Slot8();
    virtual void SetVisible(bool bValue);   // +0x48
    virtual void SetEnabled(bool bValue);   // +0x50

    char pad8[0x50 - 8];
    bool active;                            // 0x50
    bool visible;                           // 0x51
    char pad52[6];
    Widget** begin;                    // 0x58
    unsigned long long count;           // 0x60
};
struct DialogPanel : Widget
{
    char pad068[0x239 - 0x68];
    bool m_showBorder;                      // 0x239
    char pad23A[6];
    Widget* m_templates;                    // 0x240

    void ShowBorder(bool bShow);
    void OnActivate();
};
Widget* sub_00000001405F7C10(Widget* pRoot, const char* szName);   // 0x00000001405F7C10
// iblis: differs the same object under the type this unit uses
void sub_00000001405FECC0(Widget* pObject);   // 0x00000001405FECC0
// iblis: differs the same object under the type this unit uses
void sub_00000001401D8B30(DialogPanel* pPanel, Data_1401D8B30* pData);   // 0x00000001401D8B30

inline Data_1401D8B30* FindData(const Map_1400932B0* pMap, unsigned long long nKey)
{
    Node_1400932B0* pNode = pMap->Find(nKey);
    if (!pNode)
        return nullptr;
    return *pNode->pEntry->pValue;
}
inline void Widget_OnActivate(Widget* pWidget)
{
    Widget** ppEnd = pWidget->begin + pWidget->count;
    for (Widget** ppChild = pWidget->begin; ppChild != ppEnd; ++ppChild)
    {
        if ((*ppChild)->active)
            (*ppChild)->OnActivate();
    }
}
typedef void (*Method)(Widget*, bool);
struct Vtbl { void* p[9]; Method SetVisible; Method SetEnabled; };
struct Raw { Vtbl* pVtbl; };
inline void CallVt(Widget* pWidget, Method Vtbl::*pm, bool b) { Method pfn = ((Raw*)pWidget)->pVtbl->*pm; pfn(pWidget, b); }
inline void CallSlot(Widget* pWidget, int nSlot, bool bValue)
{
    typedef void (*Method)(Widget*, bool);
    Method pfn = (*(Method**)pWidget)[nSlot];
    pfn(pWidget, bValue);
}
inline void DialogPanel::ShowBorder(bool bShow)
{
    Widget* pCatcher = sub_00000001405F7C10(this, "ClickCatcher");
    if (pCatcher)
    {
        pCatcher->SetVisible(bShow);
        pCatcher->SetEnabled(bShow);
    }
    Widget* pBorder = sub_00000001405F7C10(this, "DialogBorder");
    if (pBorder)
    {
        { Method pfn = ((Raw*)pBorder)->pVtbl->SetVisible; bool b = false; if (bShow && m_showBorder) b = true; pfn(pBorder, b); }
        { Method pfn = ((Raw*)pBorder)->pVtbl->SetEnabled; bool b = false; if (bShow && m_showBorder) b = true; pfn(pBorder, b); }
    }
}

// Opening the dialog: takes a hold on the shared counter, hides its templates and border, fills itself from its data, then passes the opening on.
// 0x00000001401D7DE0
void DialogPanel::OnActivate()
{
    static Initializer_0000000140C83C60 s_tInit;
    ++*(int*)g_0000000141E9ACD0;
    m_templates = sub_00000001405F7C10(this, "Templates");
    m_templates->SetVisible(false);
    m_templates->SetEnabled(false);
    ShowBorder(false);
    Data_1401D8B30* pData = FindData((const Map_1400932B0*)g_0000000141E076B0, 0x825996A80BE4B12Eull);
    if (pData)
        sub_00000001401D8B30(this, pData);
    sub_00000001405FECC0(this);
    Widget_OnActivate(this);
}
