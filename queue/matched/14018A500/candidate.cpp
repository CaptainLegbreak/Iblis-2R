// The inventory panel starts afresh: shows and resets its tabs (the controller's when the switcher is open) and forgets the
// texts and slots that it was given.
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void* Allocate(unsigned long long, unsigned long long); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// FNV-1a over a string, one character a step (the compiler folds the first step into the seed at each call).
// 0x00000001400649B0
inline unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_00000001400649B0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}
inline unsigned long long HashName(const char* szName)
{
    return sub_00000001400649B0(szName, 0xCBF29CE484222325ull);
}
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
struct Event_14018A500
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
    virtual void Send(Event_14018A500* pEvent);
};
static UI* g_0000000141EF6910;   // 0x0000000141EF6910
// non-original: gives the pointer a writer, as the program has one; the link step saw that the calls here leave it alone
void SetUI_14018A500(UI* pUI) { g_0000000141EF6910 = pUI; }
struct Widget
{
    virtual void Slot0();
    char pad8[0x50 - 8];
    bool active;                            // 0x50
    bool visible;                           // 0x51
};
struct Tabs_14018A500 : Widget
{
    char pad58[0x558 - 0x58];
    int nTabs;                              // 0x558
    char pad55C[0xB30 - 0x55C];
    Event_14018A500 tChanged;                       // 0xB30
    Event_14018A500 aChosen[19];                    // 0xB50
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
            sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tChanged), &nSelected, sizeof(nSelected));
            if (g_0000000141EF6910)
                g_0000000141EF6910->Send(&tChanged);
        }
        if (nSelected != -1)
        {
            int nChosen = nSelected;
            if (aChosen[nChosen].nManager && aChosen[nChosen].nEvent && g_0000000141EF6910)
                g_0000000141EF6910->Send(&aChosen[nChosen]);
        }
    }
};
void sub_000000014066A870(Tabs_14018A500* pTabs, int nTab, bool bValue);   // 0x000000014066A870
Widget* sub_000000014068FC60(UI* pUI, const char* szName);   // 0x000000014068FC60
struct Text_14018A500
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    ~Text_14018A500()
    {
        if (nCapacity >= 0)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};
inline void* operator new(size_t, void* pPlace) { return pPlace; }
struct TextNode_14018A500
{
    TextNode_14018A500* pNext;                      // 0x00
    Text_14018A500 tText;                           // 0x08
};
struct SlotNode_14018A500
{
    SlotNode_14018A500* pNext;                      // 0x00
};
template <typename Node>
struct Table_14018A500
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
                    sub_0000000140BB4BD0()->Free(pNode);
                    pNode = pNext;
                }
                ppBuckets[i] = nullptr;
            }
        }
        nSize = 0;
    }
};
struct Inventory_14018A500 : Widget
{
    char pad58[0x448 - 0x58];
    Tabs_14018A500* pTabs;                          // 0x448
    Tabs_14018A500* pSwitcherTabs;                  // 0x450
    Table_14018A500<TextNode_14018A500> tTexts;             // 0x458
    Table_14018A500<SlotNode_14018A500> tSlots;             // 0x478

    Tabs_14018A500* GetTabs()
    {
        if (IsOpen("UISwitcher"))
            return pSwitcherTabs;
        return pTabs;
    }
    static bool IsOpen(const char* szName)
    {
        if (!g_0000000141EF6910)
            return false;
        Widget* pPanel = sub_000000014068FC60(g_0000000141EF6910, szName);
        return pPanel && pPanel->visible;
    }
};

// 0x000000014018A500
void sub_000000014018A500(Widget* root)
{
    Inventory_14018A500* pInventory = static_cast<Inventory_14018A500*>(root);
    Tabs_14018A500* pTabs = pInventory->GetTabs();
    if (pTabs)
    {
        for (int i = 0; i < pTabs->nTabs; ++i)
            sub_000000014066A870(pTabs, i, false);
        pTabs->Select(-1);
    }
    pInventory->tTexts.Clear();
    pInventory->tSlots.Clear();
}
