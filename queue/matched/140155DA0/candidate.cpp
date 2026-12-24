// The inventory panel starts afresh: shows and resets its tabs (the controller's when the switcher is open) and forgets the
// texts and slots that it was given.
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void* Allocate(unsigned long long, unsigned long long); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// FNV-1a over a string, one character a step (the compiler folds the first step into the seed at each call).
// 0x000000014005FAB0
inline unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_000000014005FAB0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}
inline unsigned long long HashName(const char* szName)
{
    return sub_000000014005FAB0(szName, 0xCBF29CE484222325ull);
}
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
struct Event_140155DA0
{
    unsigned long long nManager;            // 0x00
    unsigned long long nEvent;              // 0x08
    void* pData;                            // 0x10
    bool bOwned;                            // 0x18
};
struct UI
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140155DA0* pEvent);
};
static UI* g_0000000141E076A8;   // 0x0000000141E076A8
// non-original: gives the pointer a writer, as the program has one; the link step saw that the calls here leave it alone
void SetUI_140155DA0(UI* pUI) { g_0000000141E076A8 = pUI; }
struct Widget
{
    virtual void Slot0();
    char pad8[0x50 - 8];
    bool active;                            // 0x50
    bool visible;                           // 0x51
};
struct Tabs_140155DA0 : Widget
{
    char pad58[0x558 - 0x58];
    int nTabs;                              // 0x558
    char pad55C[0xB30 - 0x55C];
    Event_140155DA0 tChanged;                       // 0xB30
    Event_140155DA0 aChosen[19];                    // 0xB50
    char padDB0[0xDC4 - 0xDB0];
    int nSelected;                          // 0xDC4

    void Select(int nTab)
    {
        int nOld = nSelected;
        nSelected = nTab;
        if (nOld == nTab)
            return;
        if (tChanged.nManager && tChanged.nEvent)
        {
            tChanged.bOwned = false;
            sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tChanged), &nSelected, sizeof(nSelected));
            if (g_0000000141E076A8)
                g_0000000141E076A8->Send(&tChanged);
        }
        if (nSelected != -1)
        {
            int nChosen = nSelected;
            if (aChosen[nChosen].nManager && aChosen[nChosen].nEvent && g_0000000141E076A8)
                g_0000000141E076A8->Send(&aChosen[nChosen]);
        }
    }
};
void sub_00000001405FAF30(Tabs_140155DA0* pTabs, int nTab, bool bValue);   // 0x00000001405FAF30
Widget* sub_0000000140620140(UI* pUI, const char* szName);   // 0x0000000140620140
struct Text_140155DA0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    ~Text_140155DA0()
    {
        if (nCapacity >= 0)
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};
inline void* operator new(size_t, void* pPlace) { return pPlace; }
struct TextNode_140155DA0
{
    TextNode_140155DA0* pNext;                      // 0x00
    Text_140155DA0 tText;                           // 0x08
};
struct SlotNode_140155DA0
{
    SlotNode_140155DA0* pNext;                      // 0x00
};
template <typename Node>
struct Table_140155DA0
{
    unsigned long long nBuckets;            // 0x00
    Node** ppBuckets;                       // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoad;                         // 0x18

    void Clear()
    {
        if (ppBuckets)
        {
            for (unsigned long long i = 0; i < nBuckets; ++i)
            {
                Node* pNode = ppBuckets[i];
                while (pNode)
                {
                    Node* pNext = pNode->pNext;
                    pNode->~Node();
                    sub_0000000140B3AC60()->Free(pNode);
                    pNode = pNext;
                }
                ppBuckets[i] = nullptr;
            }
        }
        nSize = 0;
    }
};
struct Inventory_140155DA0 : Widget
{
    char pad58[0x448 - 0x58];
    Tabs_140155DA0* pTabs;                          // 0x448
    Tabs_140155DA0* pSwitcherTabs;                  // 0x450
    Table_140155DA0<TextNode_140155DA0> tTexts;             // 0x458
    Table_140155DA0<SlotNode_140155DA0> tSlots;             // 0x478

    Tabs_140155DA0* GetTabs()
    {
        if (IsOpen("UISwitcher"))
            return pSwitcherTabs;
        return pTabs;
    }
    static bool IsOpen(const char* szName)
    {
        if (!g_0000000141E076A8)
            return false;
        Widget* pPanel = sub_0000000140620140(g_0000000141E076A8, szName);
        return pPanel && pPanel->visible;
    }
};

// 0x0000000140155DA0
void sub_0000000140155DA0(Widget* root)
{
    Inventory_140155DA0* pInventory = static_cast<Inventory_140155DA0*>(root);
    Tabs_140155DA0* pTabs = pInventory->GetTabs();
    if (pTabs)
    {
        for (int i = 0; i < pTabs->nTabs; ++i)
            sub_00000001405FAF30(pTabs, i, false);
        pTabs->Select(-1);
    }
    pInventory->tTexts.Clear();
    pInventory->tSlots.Clear();
}
