#include <cstring>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
// iblis: differs the same object under the type this unit uses

inline unsigned long long TextLength(const char* szText)
{
    unsigned long long nLength = 0;
    if (*szText)
        nLength = strlen(szText);
    return nLength;
}

// A string; the top bit of its capacity marks storage it does not own.
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18
};
void sub_000000014005CEC0(String_140035890* pString, unsigned long long nCapacity);   // 0x000000014005CEC0

// A string with its first 512 bytes in place.
struct String512_1404DF170 : String_140035890
{
    char aMore[0x1F0];                      // 0x28

    __forceinline String512_1404DF170()
    {
        pData = aBuffer;
        nSize = 0;
        nCapacity = 0x1FF;
        bNotOwned = 1;
        pData[0] = '\0';
    }
    __forceinline explicit String512_1404DF170(const char* szText)
    {
        pData = aBuffer;
        nSize = 0;
        nCapacity = 0xF;
        bNotOwned = 1;
        pData[0] = '\0';
        unsigned long long nLength = 0;
        if (*szText)
        {
            nLength = strlen(szText);
            nCapacity = 0x1FF;
            bNotOwned = 1;
            sub_000000014005CEC0(this, nLength);
            if (nLength)
                memcpy(pData, szText, nLength);
        }
        else
        {
            nCapacity = 0x1FF;
            bNotOwned = 1;
            sub_000000014005CEC0(this, nLength);
        }
        pData[nLength] = '\0';
        nSize = nLength;
    }
    String512_1404DF170(String512_1404DF170&& tOther);   // 0x00000001404DF170
    __forceinline ~String512_1404DF170()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
    __forceinline void Assign(const char* szText) { sub_0000000140069E00(this, szText, TextLength(szText)); }
};

struct StringView_1401EB9D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
void* sub_00000001404C3C50(const StringView_1401EB9D0* pName);   // 0x00000001404C3C50
void* sub_00000001404C3B50(unsigned short wKey, void* pDefault);   // 0x00000001404C3B50
int sub_00000001400A3C50(const char* szBuffer, const char* szFormat, ...);   // 0x00000001400A3C50
unsigned short sub_00000001404EDC90(int nQuest);   // 0x00000001404EDC90
extern void* g_00000001419F0968;   // 0x00000001419F0968
// The filter the player typed, or _N for quest N.
extern void* g_00000001419F50A8;   // 0x00000001419F50A8
// iblis: differs the same object under the type this unit uses

struct WidgetType
{
    void* p00;
    void* p08;
    WidgetType* parent;                      // 0x10
};
WidgetType* sub_0000000140675C90();   // 0x0000000140675C90

struct Color_1404DB7A0
{
    float fRed;
    float fGreen;
    float fBlue;
    float fAlpha;
};
struct Widget
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void SetEnabled(bool bEnabled);   // 0x48
    virtual void SetVisible(bool bVisible);   // 0x50
    virtual WidgetType* GetType();            // 0x58
};
struct TextWidget_1404DB7A0 : Widget
{
    char unk0x08[0x80];
    String_140035890 tText;                 // 0x88
    char unk0xB0[0x0C];
    Color_1404DB7A0 tColor;                 // 0xBC

    void sub_00000001406770C0();   // 0x00000001406770C0
    __forceinline void SetText(const String512_1404DF170& tNewText)
    {
        sub_0000000140069E00(&tText, tNewText.pData, tNewText.nSize);
        sub_00000001406770C0();
    }
};
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x0000000140667600

template <class T, WidgetType* (*pfnType)()>
__forceinline T* Cast(Widget* pWidget)
{
    if (pWidget)
    {
        WidgetType* pWanted = pfnType();
        for (WidgetType* pType = pWidget->GetType(); pType; pType = pType->parent)
        {
            if (pType == pWanted)
                return static_cast<T*>(pWidget);
        }
    }
    return nullptr;
}

struct Panel_1404DB7A0 : Widget
{
    char unk0x0008[0x10D0];
    Color_1404DB7A0 tFilterColor;           // 0x10D8
    Color_1404DB7A0 tEmptyColor;            // 0x10E8
};

__forceinline String512_1404DF170 GetFilterText()
{
    if ((*(String_140035890*)&g_00000001419F50A8).nSize == 0)
    {
        const StringView_1401EB9D0 tName = { "EmptyGameNameFilter", 0x13 };
        String512_1404DF170 tText(static_cast<const char*>(sub_00000001404C3C50(&tName)));
        return String512_1404DF170(static_cast<String512_1404DF170&&>(tText));
    }
    const char* szFilter = (*(String_140035890*)&g_00000001419F50A8).pData;
    String512_1404DF170 tText;
    if (*szFilter != '_')
        tText.Assign(szFilter);
    else
    {
        int nQuest = -1;
        sub_00000001400A3C50(szFilter, "_%d", &nQuest);
        tText.Assign(static_cast<const char*>(sub_00000001404C3B50(sub_00000001404EDC90(nQuest), g_00000001419F0968)));
    }
    return String512_1404DF170(static_cast<String512_1404DF170&&>(tText));
}

// Shows the game list's name filter, or the text that stands for none, in the colour that goes with it.
// 0x00000001404DB7A0
void sub_00000001404DB7A0(Panel_1404DB7A0* pPanel)
{
    if (TextWidget_1404DB7A0* pText = Cast<TextWidget_1404DB7A0, sub_0000000140675C90>(UI_FindDescendantByName(pPanel, "GameNameFilterText")))
    {
        const String512_1404DF170 tFilter = GetFilterText();
        pText->SetText(tFilter);
        const Color_1404DB7A0* pColor = &pPanel->tEmptyColor;
        if ((*(String_140035890*)&g_00000001419F50A8).nSize)
            pColor = &pPanel->tFilterColor;
        pText->tColor = *pColor;
    }
}
