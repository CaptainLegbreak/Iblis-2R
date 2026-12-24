#include <cstring>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
void sub_00000001400648B0(void* pString, const char* pText, unsigned long long nLength);   // 0x00000001400648B0
// iblis: differs the same object under the type this unit uses

inline unsigned long long TextLength(const char* szText)
{
    unsigned long long nLength = 0;
    if (*szText)
        nLength = strlen(szText);
    return nLength;
}

// A string; the top bit of its capacity marks storage it does not own.
struct String_1400357E0
{
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18
};

// A string with its first 512 bytes in place.
struct String512_140492990 : String_1400357E0
{
    char aMore[0x1F0];                      // 0x28

    __forceinline String512_140492990()
    {
        pData = aBuffer;
        nSize = 0;
        nCapacity = 0x1FF;
        bNotOwned = 1;
        pData[0] = '\0';
    }
    __forceinline explicit String512_140492990(const char* szText)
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
            this->reserve(nLength);
            if (nLength)
                memcpy(pData, szText, nLength);
        }
        else
        {
            nCapacity = 0x1FF;
            bNotOwned = 1;
            this->reserve(nLength);
        }
        pData[nLength] = '\0';
        nSize = nLength;
    }
    String512_140492990(String512_140492990&& tOther);   // 0x0000000140492990
    __forceinline ~String512_140492990()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
    __forceinline void Assign(const char* szText) { sub_00000001400648B0(this, szText, TextLength(szText)); }
};

struct StringView_1401A9400
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
void* sub_0000000140477D70(const StringView_1401A9400* pName);   // 0x0000000140477D70
void* sub_0000000140477C70(unsigned short wKey, void* pDefault);   // 0x0000000140477C70
int sub_0000000140093350(const char* szBuffer, const char* szFormat, ...);   // 0x0000000140093350
unsigned short sub_00000001404A0F00(int nQuest);   // 0x00000001404A0F00
extern void* g_00000001419018F8;   // 0x00000001419018F8
// The filter the player typed, or _N for quest N.
extern String_1400357E0 g_0000000141906378;   // 0x0000000141906378

struct WidgetType
{
    void* p00;
    void* p08;
    WidgetType* parent;                      // 0x10
};
WidgetType* sub_00000001406063D0();   // 0x00000001406063D0

struct Color_14048EFC0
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
struct TextWidget_14048EFC0 : Widget
{
    char unk0x08[0x80];
    String_1400357E0 tText;                 // 0x88
    char unk0xB0[0x0C];
    Color_14048EFC0 tColor;                 // 0xBC

    void sub_0000000140607800();   // 0x0000000140607800
    __forceinline void SetText(const String512_140492990& tNewText)
    {
        sub_00000001400648B0(&tText, tNewText.pData, tNewText.nSize);
        sub_0000000140607800();
    }
};
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x00000001405F7CC0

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

struct Panel_14048EFC0 : Widget
{
    char unk0x0008[0x10D0];
    Color_14048EFC0 tFilterColor;           // 0x10D8
    Color_14048EFC0 tEmptyColor;            // 0x10E8
};

__forceinline String512_140492990 GetFilterText()
{
    if (g_0000000141906378.nSize == 0)
    {
        const StringView_1401A9400 tName = { "EmptyGameNameFilter", 0x13 };
        String512_140492990 tText(static_cast<const char*>(sub_0000000140477D70(&tName)));
        return String512_140492990(static_cast<String512_140492990&&>(tText));
    }
    const char* szFilter = g_0000000141906378.pData;
    String512_140492990 tText;
    if (*szFilter != '_')
        tText.Assign(szFilter);
    else
    {
        int nQuest = -1;
        sub_0000000140093350(szFilter, "_%d", &nQuest);
        tText.Assign(static_cast<const char*>(sub_0000000140477C70(sub_00000001404A0F00(nQuest), g_00000001419018F8)));
    }
    return String512_140492990(static_cast<String512_140492990&&>(tText));
}

// Shows the game list's name filter, or the text that stands for none, in the colour that goes with it.
// 0x000000014048EFC0
void sub_000000014048EFC0(Panel_14048EFC0* pPanel)
{
    if (TextWidget_14048EFC0* pText = Cast<TextWidget_14048EFC0, sub_00000001406063D0>(UI_FindDescendantByName(pPanel, "GameNameFilterText")))
    {
        const String512_140492990 tFilter = GetFilterText();
        pText->SetText(tFilter);
        const Color_14048EFC0* pColor = &pPanel->tEmptyColor;
        if (g_0000000141906378.nSize)
            pColor = &pPanel->tFilterColor;
        pText->tColor = *pColor;
    }
}
