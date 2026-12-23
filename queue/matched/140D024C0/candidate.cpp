// Selects an entry of the loot filter list: shows its name in the editor, and sets the color of its state.
extern "C" unsigned long long __cdecl strlen(const char* szText);
extern "C" void* __cdecl memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(strlen)
inline unsigned long long Length_140D024C0(const char* szText)
{
    return *szText ? strlen(szText) : 0;
}
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void* Allocate(unsigned long long, unsigned long long); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct IAllocator_00000001415B6610
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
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
struct Event_140D024C0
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
    virtual void Send(Event_140D024C0* pEvent);
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

inline void Send(Event_140D024C0* pEvent)
{
    if (g_0000000141EF6910)
        g_0000000141EF6910->Send(pEvent);
    if (pEvent->pData)
        (&g_0000000141A87F18)->Free(pEvent->pData);
}
struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
// A string with a 16-byte buffer of its own; the top bit of its capacity marks storage it does not own.
struct String_140D024C0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    explicit String_140D024C0(const char* szText)
    {
        sub_000000014005CDA0(reinterpret_cast<String_140035890*>(this), szText, Length_140D024C0(szText));
    }
    ~String_140D024C0()
    {
        if (!bNotOwned)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};
struct Entry_140D024C0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual bool IsEditable();              // +0x28
    bool b08;                               // 0x08
    char pad09[7];
    void* p10;                              // 0x10
    const char* pName;                      // 0x18
    unsigned long long nName;               // 0x20
    unsigned char nState;                   // 0x28
};
struct Text_140D024C0
{
    char pad000[0x88];
    char tText[0x28];                       // 0x088
    char pad0B0[0x1F7 - 0xB0];
    bool b1F7;                              // 0x1F7
};
struct Panel_1406770C0
{
    void sub_00000001406770C0();   // 0x00000001406770C0
};
struct sub_00000001406B9730_Owner;
void sub_00000001406B97E0(sub_00000001406B9730_Owner* pThis);   // 0x00000001406B97E0
struct Toggle_140D024C0
{
    char pad000[0xA88];
    int nState;                             // 0xA88
    char padA8C[0xBD0 - 0xA8C];
    unsigned short nCategory;               // 0xBD0
    void SetState(int n);
};
inline void Toggle_140D024C0::SetState(int n)
{
    nState = n;
    sub_00000001406B97E0(reinterpret_cast<sub_00000001406B9730_Owner*>(this));
}
struct Icon_140D024C0
{
    char pad000[0x94];
    float fAlpha;                           // 0x094
    void SetAlpha(float f) { fAlpha = f; }
};
struct Panel_140D024C0
{
    char pad000[0x55C];
    unsigned short nCategory;               // 0x55C
    char pad55E[0x570 - 0x55E];
    char tFilter[0x28];                     // 0x570
    char pad598[0x850 - 0x598];
    Toggle_140D024C0* pToggle;                      // 0x850
    Text_140D024C0* pText;                          // 0x858
    void* pEditor;                          // 0x860
    Icon_140D024C0* pIcon;                          // 0x868
    float fOn;                              // 0x870
    float fOff;                             // 0x874
    Entry_140D024C0* pSelected;                     // 0x878
};
struct FilterRow;
void sub_0000000140D02710(FilterRow* pRow, unsigned char bShow);   // 0x0000000140D02710
struct Holder_14019B7E0;
struct Entry_14019B7E0;
void sub_000000014019B7E0(Holder_14019B7E0* pHolder, Entry_14019B7E0* pSource);   // 0x000000014019B7E0
struct Object;
void sub_000000014067BB50(Object* pObject, unsigned char nMode);   // 0x000000014067BB50

// 0x0000000140D024C0
void sub_0000000140D024C0(Panel_140D024C0* pPanel, Entry_140D024C0* pEntry)
{
    if (!pEntry)
        return;
    if (!pEntry->p10)
        return;
    if (pPanel->pSelected != pEntry)
    {
        sub_0000000140D02710(reinterpret_cast<FilterRow*>(pPanel), pEntry->b08);
        Text_140D024C0* pText = pPanel->pText;
        reinterpret_cast<String_140035890*>(pText->tText)->assign(pEntry->pName, pEntry->nName);
        reinterpret_cast<Panel_1406770C0*>(pText)->sub_00000001406770C0();
        {
            String_140D024C0 tFilter(pPanel->pText->b1F7 && pEntry->nName ? pEntry->pName : "");
            reinterpret_cast<String_140035890*>(pPanel->tFilter)->assign(tFilter.pData, tFilter.nSize);
        }
        pPanel->pToggle->nCategory = pPanel->nCategory;
        void* pEditor = pPanel->pEditor;
        if (pEditor)
        {
            unsigned short nCategory = pPanel->nCategory;
            auto nEvent = HashName("ExpandCategory");
            auto nTarget = HashName("LootFilterItemPanelMessage");
            Event_140D024C0 tEvent;
            tEvent.pData = nullptr;
            tEvent.nManager = nTarget;
            tEvent.nEvent = nEvent;
            tEvent.bOwned = false;
            sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), &nCategory, sizeof(nCategory));
            sub_000000014019B7E0(static_cast<Holder_14019B7E0*>(pEditor), reinterpret_cast<Entry_14019B7E0*>(&tEvent));
            if (tEvent.pData)
                (&g_0000000141A87F18)->Free(tEvent.pData);
        }
        pPanel->pSelected = pEntry;
    }
    Icon_140D024C0* pIcon = pPanel->pIcon;
    pIcon->SetAlpha(!pEntry->nState ? pPanel->fOff : pPanel->fOn);
    pPanel->pToggle->SetState(pEntry->nState % 3u);
    if (Object* pObject = static_cast<Object*>(pPanel->pEditor))
        sub_000000014067BB50(pObject, pEntry->IsEditable());
}
