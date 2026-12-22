#include <cstring>

struct IAllocator_415AEB00;
struct IAllocatorVtbl_85FD60
{
    void* pSlots[4];
    void (*Free)(IAllocator_415AEB00* pThis, void* pMemory);
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_85FD60* pVtbl;
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pMemory = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            pAllocator->pVtbl->Free(pAllocator, pMemory);
        }
    }
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct StringView_1401EB9D0
{
    const char* pData;          // 0x00
    unsigned long long nSize;   // 0x08
};
void* sub_00000001404C3C50(const StringView_1401EB9D0* pName);   // 0x00000001404C3C50

struct Widget;
struct Screen_140D02900
{
    char _unk0x00[0x440];
    Widget* pWidget;            // 0x440
};
Widget* sub_000000014018B0C0();   // 0x000000014018B0C0
void sub_0000000140670C80(Widget* pWidget, int nIndex, const String_140035890& tText);   // 0x0000000140670C80


inline unsigned long long Length_140D02900(const char* psz)
{
    if (*psz)
        return strlen(psz);
    return 0;
}

struct Group_140D02900
{
    char unk0x000[0xA88];
    bool bExpanded;                         // 0xA88
};

struct Panel_140D02900
{
    char unk0x000[0x860];
    Group_140D02900* pGroup;                // 0x860
};

// Sets the loot filter category button's text 2 to "collapse" or "expand", whichever the group's state calls for.
// 0x0000000140D02900
void sub_0000000140D02900(Panel_140D02900* pThis)
{
    if (!pThis->pGroup)
        return;
    Screen_140D02900* pScreen = (Screen_140D02900*)sub_000000014018B0C0();
    if (pScreen)
    {
        Widget* pWidget = pScreen->pWidget;
        if (pWidget)
        {
            StringView_1401EB9D0 tName;
            tName.nSize = pThis->pGroup->bExpanded ? 0x1A : 0x18;
            tName.pData = pThis->pGroup->bExpanded ? "LootFilterCollapseCategory" : "LootFilterExpandCategory";
            const char* pszText = (const char*)sub_00000001404C3C50(&tName);
            String_140035890 tText;
            sub_000000014005CDA0(&tText, pszText, Length_140D02900(pszText));
            sub_0000000140670C80(pWidget, 2, tText);
        }
    }
}
