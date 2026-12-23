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
struct Screen_140CEDB00
{
    char _unk0x00[0x440];
    Widget* pWidget;            // 0x440
};
Widget* sub_000000014018B0C0();   // 0x000000014018B0C0
void sub_0000000140670C80(Widget* pWidget, int nIndex, const String_140035890& tText);   // 0x0000000140670C80

inline unsigned long long Length_140CB4C00(const char* psz)
{
    if (*psz)
        return strlen(psz);
    return 0;
}

__forceinline const char* GetText_140CB4C00(StringView_1401EB9D0 tName)
{
    return (const char*)sub_00000001404C3C50(&tName);
}
struct Item_140CB4C00
{
    char unk0x000[0xA88];
    bool bExpanded;                         // 0xA88
};
struct Object_140CB4C00
{
    char unk0x000[0x890];
    Item_140CB4C00* pItem;                  // 0x890
    char unk0x898[0x8B8 - 0x898];
    int nMode;                              // 0x8B8
};
struct Focus_140CB4C00
{
    char unk0x000[0x190];
    Object_140CB4C00* pObject;              // 0x190
};
struct UI
{
    char unk0x000[0xD0];
    Focus_140CB4C00* group;                 // 0x0D0
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
struct Handler_140670F90;
void sub_0000000140670F90(Handler_140670F90* pThis, int nValue);   // 0x0000000140670F90

// Sets the first of the controller prompts to expanding or collapsing the list entry while the object has the focus.
// 0x0000000140CB4C00
void sub_0000000140CB4C00(Object_140CB4C00* pObject)
{
    if (pObject->nMode != 0)
        return;

    Screen_140CEDB00* pScreen = (Screen_140CEDB00*)sub_000000014018B0C0();
    if (pScreen)
    {
        Widget* pWidget = pScreen->pWidget;
        if (!pWidget)
            return;
        UI* pManager = g_0000000141EF6910;
        if (pManager->group->pObject == pObject)
        {
            const char* pszText = pObject->pItem->bExpanded ? GetText_140CB4C00({ "ChronicleCollapseListEntry", 0x1a })
                                                           : GetText_140CB4C00({ "ChronicleExpandListEntry", 0x18 });
            String_140035890 tText;
            sub_000000014005CDA0(&tText, pszText, Length_140CB4C00(pszText));
            sub_0000000140670C80(pWidget, 0, tText);
        }
        else
            sub_0000000140670F90((Handler_140670F90*)pWidget, 0);
    }
}
