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

inline unsigned long long Length_140CD13C0(const char* psz)
{
    if (*psz)
        return strlen(psz);
    return 0;
}

__forceinline const char* GetText_140CD13C0(StringView_1401EB9D0 tName)
{
    return (const char*)sub_00000001404C3C50(&tName);
}
struct Item_140CD13C0
{
    char unk0x000[0xA88];
    bool bExpanded;                         // 0xA88
};
struct Object_140CD13C0
{
    char unk0x000[0x544];
    int nSelected;                          // 0x544
    char unk0x548[0x840 - 0x548];
    Item_140CD13C0* pItem;                  // 0x840
    char unk0x848[0x868 - 0x848];
    int nMode;                              // 0x868
    char unk0x86C[0x870 - 0x86C];
    Item_140CD13C0** ppItems;               // 0x870
    unsigned long long nItems;              // 0x878
};
struct Focus_140CD13C0
{
    char unk0x000[0x190];
    Object_140CD13C0* pObject;              // 0x190
};
struct UI
{
    char unk0x000[0xD0];
    Focus_140CD13C0* group;                 // 0x0D0
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
struct Handler_140670F90;
void sub_0000000140670F90(Handler_140670F90* pThis, int nValue);   // 0x0000000140670F90

// Sets the first of the controller prompts to expanding or collapsing the list entry while it is the selected one.
// 0x0000000140CD13C0
void sub_0000000140CD13C0(Object_140CD13C0* pObject)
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
        if (pManager->group->pObject == pObject && pObject->nItems > pObject->nSelected &&
            pObject->ppItems[pObject->nSelected] == pObject->pItem)
        {
            const char* pszText = pObject->pItem->bExpanded ? GetText_140CD13C0({ "ChronicleCollapseListEntry", 0x1a })
                                                           : GetText_140CD13C0({ "ChronicleExpandListEntry", 0x18 });
            String_140035890 tText;
            sub_000000014005CDA0(&tText, pszText, Length_140CD13C0(pszText));
            sub_0000000140670C80(pWidget, 0, tText);
        }
        else
            sub_0000000140670F90((Handler_140670F90*)pWidget, 0);
    }
}
