extern "C" unsigned long long __cdecl strlen(const char*);
#pragma intrinsic(strlen)

struct StringView_1401A9400
{
    const char* pData;                                 // +0x00
    unsigned long long nSize;                          // +0x08
};
void* sub_0000000140477D70(const StringView_1401A9400* pName);   // 0x0000000140477D70
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

inline unsigned long long Length_140C71050(const char* szText)
{
    return *szText ? strlen(szText) : 0;
}

// A string with a 16-character buffer of its own; the capacity's top bit marks storage it does not own.
struct String_140C71050
{
    char* pData;                                       // +0x00
    unsigned long long nSize;                          // +0x08
    unsigned long long nCapacity : 63;                 // +0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                                  // +0x18

    explicit String_140C71050(const char* szText)
    {
        sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(this), szText, Length_140C71050(szText));
    }
    ~String_140C71050()
    {
        if (!bNotOwned)
        {
            char* const pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

// The localized text of a name.
inline const char* Localize_140C71050(const char* szName, unsigned long long nName)
{
    StringView_1401A9400 tName;
    tName.pData = szName;
    tName.nSize = nName;
    return static_cast<const char*>(sub_0000000140477D70(&tName));
}

struct Widget;
Widget* sub_0000000140156960();   // 0x0000000140156960
void sub_00000001406013D0(Widget* pWidget, int nIndex, const String_1400357E0& tText);   // 0x00000001406013D0
// iblis: differs the third argument is a whole string here, whose first two fields are the view the callee reads
struct Handler_1406016E0;
void sub_00000001406016E0(Handler_1406016E0* pThis, int nValue);   // 0x00000001406016E0
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F

struct Hud_140C71050
{
    char _unk0x000[0x440];
    Widget* pMessages;                                 // +0x440
};
struct Target_140C71050
{
    char _unk0x00[0x78];
    void* pActive;                                     // +0x78
};
struct Panel_140C71050
{
    virtual void V00();
    virtual void V01();
    virtual void Update();                             // 0x10
    char _unk0x008[0x50 - 0x08];
    bool bActive;                                      // +0x050
    bool visible;                                      // +0x051
    char _unk0x052[0x58 - 0x52];
    Panel_140C71050** ppChildren;                  // +0x058
    unsigned long long nChildren;                      // +0x060
    char _unk0x068[0x168 - 0x68];
    Target_140C71050* pTarget;                     // +0x168
    bool bShown;                                       // +0x170
};

inline void UpdateChildren_140C71050(Panel_140C71050* pPanel)
{
    if (!pPanel->bActive)
        return;
    Panel_140C71050** const ppEnd = pPanel->ppChildren + pPanel->nChildren;
    for (Panel_140C71050** ppChild = pPanel->ppChildren; ppChild != ppEnd; ++ppChild)
    {
        if ((*ppChild)->bActive)
            (*ppChild)->Update();
    }
}

inline Widget* GetMessages_140C71050()
{
    Hud_140C71050* const pHud = reinterpret_cast<Hud_140C71050*>(sub_0000000140156960());
    return pHud ? pHud->pMessages : nullptr;
}

// Shows the hint in the message area while the panel's target is active, and takes it away afterwards.
// 0x140C71050
void sub_0000000140C71050(Panel_140C71050* pThis)
{
    UpdateChildren_140C71050(pThis);
    if (!pThis->pTarget || !g_0000000141DCF25F)
        return;
    if (pThis->pTarget->pActive && !pThis->bShown)
    {
        Widget* const pMessages = GetMessages_140C71050();
        if (pMessages)
        {
            sub_00000001406013D0(pMessages, 1, reinterpret_cast<const String_1400357E0&>(static_cast<const String_140C71050&>(String_140C71050(Localize_140C71050("LootFilterUndo", 14)))));
            pThis->bShown = true;
        }
    }
    else if (!pThis->pTarget->pActive && pThis->bShown)
    {
        Widget* const pMessages = GetMessages_140C71050();
        if (pMessages)
        {
            sub_00000001406016E0(reinterpret_cast<Handler_1406016E0*>(pMessages), 1);
            pThis->bShown = false;
        }
    }
}
