#include <string.h>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct String_140CB4C00
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    String_140CB4C00(const char* szText)
    {
        sub_000000014005CDA0((String_140035890*)this, szText, *szText ? strlen(szText) : 0);
    }
    ~String_140CB4C00()
    {
        if (!bLocal)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

struct StringView_140CB4C00
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    template <unsigned long long N>
    StringView_140CB4C00(const char (&szText)[N]) : pData(szText), nSize(N - 1) {}
};
const char* sub_00000001404C3C50(const StringView_140CB4C00* pKey);   // 0x00000001404C3C50

struct Widget_140670C80;
void sub_0000000140670C80(Widget_140670C80* pWidget, int nIndex, String_140CB4C00* pText);   // 0x0000000140670C80
void sub_0000000140670F90(Widget_140670C80* pWidget, int nIndex);   // 0x0000000140670F90

struct State_140CB4C00
{
    char unk0x000[0xA88];
    bool bExpanded;                         // 0xA88
};

struct Panel_140CB4C00
{
    char unk0x000[0x890];
    State_140CB4C00* pState;                // 0x890
    char unk0x898[0x8B8 - 0x898];
    int nHidden;                            // 0x8B8
};

struct Owner_140CB4C00
{
    char unk0x000[0x440];
    Widget_140670C80* pTooltip;             // 0x440
};
struct Widget;
Widget* sub_000000014018B0C0();   // 0x000000014018B0C0

struct Hover_140CB4C00
{
    char unk0x000[0x190];
    Panel_140CB4C00* pPanel;                // 0x190
};
struct UI
{
    char unk0x000[0xD0];
    Hover_140CB4C00* pHover;                // 0xD0
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

// Shows the expand or collapse hint on the owner's tooltip while the pointer is over this list entry, else clears it.
// 0x0000000140CB4C00
void sub_0000000140CB4C00(Panel_140CB4C00* pPanel)
{
    if (pPanel->nHidden)
        return;
    Owner_140CB4C00* pOwner = (Owner_140CB4C00*)sub_000000014018B0C0();
    if (!pOwner)
        return;
    Widget_140670C80* pTooltip = pOwner->pTooltip;
    if (!pTooltip)
        return;
    if (g_0000000141EF6910->pHover->pPanel == pPanel)
    {
        const StringView_140CB4C00& tKey = pPanel->pState->bExpanded ? StringView_140CB4C00("ChronicleCollapseListEntry") : StringView_140CB4C00("ChronicleExpandListEntry");
        String_140CB4C00 tText(sub_00000001404C3C50(&tKey));
        sub_0000000140670C80(pTooltip, 0, &tText);
    }
    else
        sub_0000000140670F90(pTooltip, 0);
}
