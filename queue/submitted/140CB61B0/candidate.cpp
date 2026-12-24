// Shows the player's name and rank title on the hero panel.
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void* Allocate(unsigned long long, unsigned long long); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct WidgetType
{
    char unk0x00[0x10];
    WidgetType* parent;                     // 0x10
};
struct Widget
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void OnActivate();              // slot 6
    virtual void OnDeactivate();            // slot 7
    virtual void Slot8();
    virtual void SetVisible(bool bValue);   // +0x48
    virtual void SetEnabled(bool bValue);   // +0x50
    virtual WidgetType* GetType();          // +0x58

    char pad8[0x50 - 8];
    bool active;                            // 0x50
    bool visible;                           // 0x51
    char pad52[6];
    Widget** ppChildren;                    // 0x58
    unsigned long long nChildren;           // 0x60

    Widget** begin() { return ppChildren; }
    Widget** end() { return ppChildren + nChildren; }
};

struct Entry_0000000140667550;
struct Object_0000000140667550;
Entry_0000000140667550* sub_0000000140667550(Object_0000000140667550* pObject, const char* szName);   // 0x0000000140667550
unsigned char sub_0000000140082F30();   // 0x0000000140082F30
// iblis: differs its value has three cases here, not two
extern unsigned short g_0000000141D6795D;   // 0x0000000141D6795D
extern unsigned char g_0000000141E114AE;   // 0x0000000141E114AE
extern unsigned char g_0000000141E114AD;   // 0x0000000141E114AD
extern unsigned char g_0000000141D67CD0;   // 0x0000000141D67CD0
extern char g_0000000141D67395[61];   // 0x0000000141D67395
const char* sub_00000001406DAA40(int nClass, int nTitle, unsigned char nKind);   // 0x00000001406DAA40
extern "C" unsigned long long __cdecl strlen(const char* szText);
#pragma intrinsic(strlen)
inline unsigned long long Length_140CB61B0(const char* szText)
{
    return *szText ? strlen(szText) : 0;
}
struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};
struct Panel_1406770C0
{
    void sub_00000001406770C0();   // 0x00000001406770C0
};
struct Text_140CB61B0 : Widget
{
    char pad68[0x88 - 0x68];
    char tText[0x28];                       // 0x88

    void SetText(const char* szText)
    {
        reinterpret_cast<String_140035890*>(tText)->assign(szText, Length_140CB61B0(szText));
        reinterpret_cast<Panel_1406770C0*>(this)->sub_00000001406770C0();
    }
};
WidgetType* sub_0000000140675C90();   // 0x0000000140675C90
// A string with a 16-byte buffer of its own; the top bit of its capacity marks storage it does not own.
struct String_140CB61B0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    String_140CB61B0() : pData(aBuffer), nSize(0), nCapacity(0x800000000000000Full) { aBuffer[0] = 0; }
    ~String_140CB61B0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};
struct String_14005CEC0;
String_14005CEC0* sub_000000014005EE10(String_14005CEC0* pString, const char* pFormat, ...);   // 0x000000014005EE10

// Finds the named descendant when its type is, or derives from, the wanted one.
template <typename Type, Type* (*pfnType)()>
inline Widget* FindTyped_140CB61B0(Widget* pPanel, const char* szName)
{
    Widget* pChild = reinterpret_cast<Widget*>(sub_0000000140667550(reinterpret_cast<Object_0000000140667550*>(pPanel), szName));
    if (pChild)
    {
        WidgetType* pWanted = reinterpret_cast<WidgetType*>(pfnType());
        for (WidgetType* pType = pChild->GetType(); pType; pType = pType->parent)
        {
            if (pType == pWanted)
                return pChild;
        }
    }
    return nullptr;
}

inline int GetTitle_140CB61B0(int nProgress, unsigned char nKind, bool bSecond)
{
    int nTitle = 0;
    if (nKind != 1)
    {
        if (nProgress < 5)
            nTitle = 0;
        else if (nProgress < 10)
            nTitle = 1;
        else
            nTitle = nProgress < 15 ? 2 : 3;
    }
    else
    {
        if (nProgress < 4)
            nTitle = 0;
        else if (nProgress < 8)
            nTitle = 1;
        else
            nTitle = nProgress < 12 ? 2 : 3;
    }
    if (bSecond && nTitle)
        nTitle += 3;
    return nTitle;
}

// 0x0000000140CB61B0
void sub_0000000140CB61B0(Widget* pPanel)
{
    const unsigned char nDifficulty = sub_0000000140082F30();
    const bool bSecond = (g_0000000141D6795D >> 2) & 1;
    const unsigned char nKind = g_0000000141E114AE;
    const unsigned char nClass = g_0000000141E114AD;
    int nProgress = 0;
    switch (nDifficulty)
    {
    case 0:
        nProgress = g_0000000141D67CD0 != 1 ? 5 : 4;
        break;
    case 1:
        nProgress = g_0000000141D67CD0 == 1 ? 8 : 10;
        break;
    case 2:
        nProgress = g_0000000141D67CD0 == 1 ? 12 : 15;
        break;
    }
    if (Text_140CB61B0* pName = static_cast<Text_140CB61B0*>(FindTyped_140CB61B0<WidgetType, sub_0000000140675C90>(pPanel, "Name")))
        pName->SetText(g_0000000141D67395);
    if (Text_140CB61B0* pTitle = static_cast<Text_140CB61B0*>(FindTyped_140CB61B0<WidgetType, sub_0000000140675C90>(pPanel, "Title")))
    {
        String_140CB61B0 tTitle;
        const int nOf = nClass;
        const int nTitle = GetTitle_140CB61B0(nProgress, nKind, bSecond);
        sub_000000014005EE10(reinterpret_cast<String_14005CEC0*>(&tTitle), sub_00000001406DAA40(nOf, nTitle, nKind), g_0000000141D67395);
        reinterpret_cast<String_140035890*>(pTitle->tText)->assign(tTitle.pData, tTitle.nSize);
        reinterpret_cast<Panel_1406770C0*>(pTitle)->sub_00000001406770C0();
    }
}
