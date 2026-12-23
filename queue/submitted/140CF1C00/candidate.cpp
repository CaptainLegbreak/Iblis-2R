extern "C" unsigned long long __cdecl strlen(const char*);
#pragma intrinsic(strlen)

struct StringView_1401EB9D0
{
    const char* pData;                                 // +0x00
    unsigned long long nSize;                          // +0x08
};
void* sub_00000001404C3C50(const StringView_1401EB9D0* pName);   // 0x00000001404C3C50
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

inline unsigned long long Length_140CF1C00(const char* szText)
{
    return *szText ? strlen(szText) : 0;
}

// A string with a 16-character buffer of its own; the capacity's top bit marks storage it does not own.
struct String_140CF1C00
{
    char* pData;                                       // +0x00
    unsigned long long nSize;                          // +0x08
    unsigned long long nCapacity : 63;                 // +0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                                  // +0x18

    explicit String_140CF1C00(const char* szText)
    {
        sub_000000014005CDA0(reinterpret_cast<String_140035890*>(this), szText, Length_140CF1C00(szText));
    }
    ~String_140CF1C00()
    {
        if (!bNotOwned)
        {
            char* const pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

// The localized text of a name.
inline const char* Localize_140CF1C00(const char* szName, unsigned long long nName)
{
    StringView_1401EB9D0 tName;
    tName.pData = szName;
    tName.nSize = nName;
    return static_cast<const char*>(sub_00000001404C3C50(&tName));
}

struct Widget;
Widget* sub_000000014018B0C0();   // 0x000000014018B0C0
void sub_0000000140670C80(Widget* pWidget, int nIndex, const String_140035890& tText);   // 0x0000000140670C80
// iblis: differs the third argument is a whole string here, whose first two fields are the view the callee reads
struct Handler_140670F90;
void sub_0000000140670F90(Handler_140670F90* pThis, int nValue);   // 0x0000000140670F90
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7

struct Hud_140CF1C00
{
    char _unk0x000[0x440];
    Widget* pMessages;                                 // +0x440
};
struct Target_140CF1C00
{
    char _unk0x00[0x78];
    void* pActive;                                     // +0x78
};
struct Panel_140CF1C00
{
    virtual void V00();
    virtual void V01();
    virtual void Update();                             // 0x10
    char _unk0x008[0x50 - 0x08];
    bool bActive;                                      // +0x050
    bool visible;                                      // +0x051
    char _unk0x052[0x58 - 0x52];
    Panel_140CF1C00** ppChildren;                  // +0x058
    unsigned long long nChildren;                      // +0x060
    char _unk0x068[0x168 - 0x68];
    Target_140CF1C00* pTarget;                     // +0x168
    bool bShown;                                       // +0x170
};

inline void UpdateChildren_140CF1C00(Panel_140CF1C00* pPanel)
{
    if (!pPanel->bActive)
        return;
    Panel_140CF1C00** const ppEnd = pPanel->ppChildren + pPanel->nChildren;
    for (Panel_140CF1C00** ppChild = pPanel->ppChildren; ppChild != ppEnd; ++ppChild)
    {
        if ((*ppChild)->bActive)
            (*ppChild)->Update();
    }
}

inline Widget* GetMessages_140CF1C00()
{
    Hud_140CF1C00* const pHud = reinterpret_cast<Hud_140CF1C00*>(sub_000000014018B0C0());
    return pHud ? pHud->pMessages : nullptr;
}

// Shows the hint in the message area while the panel's target is active, and takes it away afterwards.
// 0x140CF1C00
void sub_0000000140CF1C00(Panel_140CF1C00* pThis)
{
    UpdateChildren_140CF1C00(pThis);
    if (!pThis->pTarget || !g_0000000141EBE4B7)
        return;
    if (pThis->pTarget->pActive && !pThis->bShown)
    {
        Widget* const pMessages = GetMessages_140CF1C00();
        if (pMessages)
        {
            sub_0000000140670C80(pMessages, 1, reinterpret_cast<const String_140035890&>(static_cast<const String_140CF1C00&>(String_140CF1C00(Localize_140CF1C00("LootFilterUndo", 14)))));
            pThis->bShown = true;
        }
    }
    else if (!pThis->pTarget->pActive && pThis->bShown)
    {
        Widget* const pMessages = GetMessages_140CF1C00();
        if (pMessages)
        {
            sub_0000000140670F90(reinterpret_cast<Handler_140670F90*>(pMessages), 1);
            pThis->bShown = false;
        }
    }
}
