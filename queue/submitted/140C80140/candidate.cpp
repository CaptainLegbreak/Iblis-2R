// iblis: std:c++17
// Selects an entry of the loot filter list: shows its name in the editor, and sets the color of its state.
extern "C" unsigned long long __cdecl strlen(const char* szText);
extern "C" void* __cdecl memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(strlen)
inline unsigned long long Length_140C80140(const char* szText)
{
    return *szText ? strlen(szText) : 0;
}
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void* Allocate(unsigned long long, unsigned long long); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct IAllocator_0000000141527E90
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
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
struct Event_140C80140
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
    virtual void Send(Event_140C80140* pEvent);
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

inline void Send(Event_140C80140* pEvent)
{
    if (g_0000000141E076A8)
        g_0000000141E076A8->Send(pEvent);
    if (pEvent->pData)
        (&g_0000000141998D18)->Free(pEvent->pData);
}
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
// A string with a 16-byte buffer of its own; the top bit of its capacity marks storage it does not own.
struct String_140C80140
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    explicit String_140C80140(const char* szText)
    {
        sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(this), szText, Length_140C80140(szText));
    }
    ~String_140C80140()
    {
        if (!bNotOwned)
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};
struct Entry_140C80140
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
struct Text_140C80140
{
    char pad000[0x88];
    char tText[0x28];                       // 0x088
    char pad0B0[0x1F7 - 0xB0];
    bool b1F7;                              // 0x1F7
};
struct Panel_140607800
{
    void sub_0000000140607800();   // 0x0000000140607800
};
struct sub_0000000140649F80_Owner;
void sub_000000014064A030(sub_0000000140649F80_Owner* pThis);   // 0x000000014064A030
struct Toggle_140C80140
{
    char pad000[0xA88];
    int nState;                             // 0xA88
    char padA8C[0xBD0 - 0xA8C];
    unsigned short nCategory;               // 0xBD0
    void SetState(int n);
    void SetCategory(unsigned short n) { nCategory = n; }
};
inline void Toggle_140C80140::SetState(int n)
{
    nState = n;
    sub_000000014064A030(reinterpret_cast<sub_0000000140649F80_Owner*>(this));
}
struct Icon_140C80140
{
    char pad000[0x94];
    float fAlpha;                           // 0x094
    void SetAlpha(float f) { fAlpha = f; }
};
struct Panel_140C80140
{
    char pad000[0x55C];
    unsigned short nCategory;               // 0x55C
    char pad55E[0x570 - 0x55E];
    char tFilter[0x28];                     // 0x570
    char pad598[0x850 - 0x598];
    Toggle_140C80140* pToggle;                      // 0x850
    Text_140C80140* pText;                          // 0x858
    void* pEditor;                          // 0x860
    Icon_140C80140* pIcon;                          // 0x868
    float fOn;                              // 0x870
    float fOff;                             // 0x874
    unsigned short GetCategory() const { return nCategory; }
    void SetToggle() { pToggle->nCategory = nCategory; }
};
struct FilterRow;
void sub_0000000140C80380(FilterRow* pRow, unsigned char bShow);   // 0x0000000140C80380
struct Holder_140160500;
struct Entry_140160500;
void sub_0000000140160500(Holder_140160500* pHolder, Entry_140160500* pSource);   // 0x0000000140160500
struct Object;
void sub_000000014060C1B0(Object* pObject, unsigned char nMode);   // 0x000000014060C1B0

// 0x0000000140C80140
void sub_0000000140C80140(Panel_140C80140* pPanel, Entry_140C80140* pEntry)
{
    if (!pEntry)
        return;
    if (!pEntry->p10)
        return;
    sub_0000000140C80380(reinterpret_cast<FilterRow*>(pPanel), pEntry->b08);
    Text_140C80140* pText = pPanel->pText;
    reinterpret_cast<String_1400357E0*>(pText->tText)->assign(pEntry->pName, pEntry->nName);
    reinterpret_cast<Panel_140607800*>(pText)->sub_0000000140607800();
    {
        String_140C80140 tFilter(pPanel->pText->b1F7 && pEntry->nName ? pEntry->pName : "");
        reinterpret_cast<String_1400357E0*>(pPanel->tFilter)->assign(tFilter.pData, tFilter.nSize);
    }
    pPanel->SetToggle();
    Icon_140C80140* pIcon = pPanel->pIcon;
    pIcon->SetAlpha(!pEntry->nState ? pPanel->fOff : pPanel->fOn);
    void* pEditor = pPanel->pEditor;
    if (pEditor)
    {
        unsigned short nCategory = pPanel->nCategory;
        auto nEvent = HashName("ExpandCategory");
        auto nTarget = HashName("LootFilterItemPanelMessage");
        {
            Event_140C80140 tEvent;
            tEvent.pData = nullptr;
            tEvent.nManager = nTarget;
            tEvent.nEvent = nEvent;
            tEvent.bOwned = false;
            sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), &nCategory, sizeof(nCategory));
            sub_0000000140160500(static_cast<Holder_140160500*>(pEditor), reinterpret_cast<Entry_140160500*>(&tEvent));
            if (tEvent.pData)
                (&g_0000000141998D18)->Free(tEvent.pData);
        }
        Object* pObject = static_cast<Object*>(pPanel->pEditor);
        sub_000000014060C1B0(pObject, pEntry->IsEditable());
    }
    if (pPanel->pToggle)
        pPanel->pToggle->SetState(pEntry->nState % 3u);
}
