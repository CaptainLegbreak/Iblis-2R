struct Data_1401D8B30
{
    char p00[0xC];
    int nVersion;                               // 0x0C
};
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
    virtual void Update();                  // +0x10
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void OnActivate();              // +0x30
    virtual void Slot7();
    virtual void Slot8();
    virtual void SetVisible(bool bValue);   // +0x48
    virtual void SetEnabled(bool bValue);   // +0x50

    const char* name;                       // 0x08
    char pad10[0x50 - 0x10];
    bool active;                            // 0x50
    bool visible;                           // 0x51
    char pad52[6];
    Widget** begin;                    // 0x58
    unsigned long long count;           // 0x60
};
struct DialogPanel : Widget
{
    char pad068[0x234 - 0x68];
    int m_version;                          // 0x234
    char pad238[1];
    bool m_showBorder;                      // 0x239
    char pad23A[6];
    Widget* m_templates;                    // 0x240

    void ShowBorder(bool bShow);
    void Update();
};
Widget* sub_00000001405F7C10(Widget* pRoot, const char* szName);   // 0x00000001405F7C10
// iblis: differs the same object under the type this unit uses
void sub_00000001401D8830(DialogPanel* pPanel);   // 0x00000001401D8830
void sub_00000001401D9560(Widget* pWidget);   // 0x00000001401D9560
struct Object_1405F8A90;
struct OwnedVector_1405F89D0;
Object_1405F8A90** sub_00000001405F89D0(OwnedVector_1405F89D0* pVector, Object_1405F8A90** ppWhere);   // 0x00000001405F89D0
// iblis: differs the same object under the type this unit uses
void sub_00000001401D8B30(DialogPanel* pPanel, Data_1401D8B30* pData);   // 0x00000001401D8B30

inline Data_1401D8B30* FindData(const Map_1400932B0* pMap, unsigned long long nKey)
{
    Node_1400932B0* pNode = pMap->Find(nKey);
    if (!pNode)
        return nullptr;
    return *pNode->pEntry->pValue;
}
inline void Widget_Update(Widget* pWidget)
{
    if (!pWidget->active)
        return;
    Widget** ppEnd = pWidget->begin + pWidget->count;
    for (Widget** ppChild = pWidget->begin; ppChild != ppEnd; ++ppChild)
    {
        if ((*ppChild)->active)
            (*ppChild)->Update();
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

inline bool IsSameName(const char* szLeft, const char* szRight)
{
    int nLeft = (unsigned char)*szLeft++;
    auto value1 = (unsigned char)*szRight++;
    int nRight = value1;
    while (nLeft)
    {
        if (nLeft != nRight)
            return false;
        auto value2 = *szLeft++;
        nLeft = (unsigned char)value2;
        nRight = (unsigned char)*szRight++;
    }
    return nLeft == nRight;
}
inline bool RemoveChild(Widget* pWidget, const char* szName)
{
    Widget** ppEnd = pWidget->begin + pWidget->count;
    for (Widget** ppChild = pWidget->begin; ppChild != ppEnd; ++ppChild)
    {
        if (IsSameName((*ppChild)->name, szName))
        {
            sub_00000001405F89D0((OwnedVector_1405F89D0*)&pWidget->begin, (Object_1405F8A90**)ppChild);
            return true;
        }
    }
    return false;
}
inline bool IsOpen(DialogPanel* pPanel) { return pPanel->visible && sub_00000001405F7C10(pPanel, "ActiveElements"); }

// Each frame: refills the dialog when its data changed, or closes it when the data is gone.
// 0x00000001401D80D0
void DialogPanel::Update()
{
    Data_1401D8B30* pData = FindData((const Map_1400932B0*)g_0000000141E076B0, 0x825996A80BE4B12Eull);
    if (pData)
    {
        if (m_showBorder)
            sub_00000001401D8830(this);
        if (pData->nVersion != m_version)
            sub_00000001401D8B30(this, pData);
        Widget_Update(this);
    }
    else if (IsOpen(this))
    {
        RemoveChild(this, "ActiveElements");
        ShowBorder(false);
        sub_00000001401D9560(this);
    }
}
