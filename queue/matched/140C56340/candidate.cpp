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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pMemory = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
            pAllocator->pVtbl->Free(pAllocator, pMemory);
        }
    }
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct StringView_1401A9400
{
    const char* pData;          // 0x00
    unsigned long long nSize;   // 0x08
};
void* sub_0000000140477D70(const StringView_1401A9400* pName);   // 0x0000000140477D70

struct Widget;
struct Screen_140C6CF70
{
    char _unk0x00[0x440];
    Widget* pWidget;            // 0x440
};
Widget* sub_0000000140156960();   // 0x0000000140156960
void sub_00000001406013D0(Widget* pWidget, int nIndex, const String_1400357E0& tText);   // 0x00000001406013D0

inline unsigned long long Length_140C56340(const char* psz)
{
    if (*psz)
        return strlen(psz);
    return 0;
}

__forceinline const char* GetText_140C56340(StringView_1401A9400 tName)
{
    return (const char*)sub_0000000140477D70(&tName);
}
struct Item_140C56340
{
    char unk0x000[0xA88];
    bool bExpanded;                         // 0xA88
};
struct Object_140C56340
{
    char unk0x000[0x544];
    int nSelected;                          // 0x544
    char unk0x548[0x840 - 0x548];
    Item_140C56340* pItem;                  // 0x840
    char unk0x848[0x868 - 0x848];
    int nMode;                              // 0x868
    char unk0x86C[0x870 - 0x86C];
    Item_140C56340** ppItems;               // 0x870
    unsigned long long nItems;              // 0x878
};
struct Focus_140C56340
{
    char unk0x000[0x190];
    Object_140C56340* pObject;              // 0x190
};
struct UI
{
    char unk0x000[0xD0];
    Focus_140C56340* group;                 // 0x0D0
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
struct Handler_1406016E0;
void sub_00000001406016E0(Handler_1406016E0* pThis, int nValue);   // 0x00000001406016E0

// Sets the first of the controller prompts to expanding or collapsing the list entry while it is the selected one.
// 0x0000000140C56340
void sub_0000000140C56340(Object_140C56340* pObject)
{
    if (pObject->nMode != 0)
        return;

    Screen_140C6CF70* pScreen = (Screen_140C6CF70*)sub_0000000140156960();
    if (pScreen)
    {
        Widget* pWidget = pScreen->pWidget;
        if (!pWidget)
            return;
        UI* pManager = g_0000000141E076A8;
        if (pManager->group->pObject == pObject && pObject->nItems > pObject->nSelected &&
            pObject->ppItems[pObject->nSelected] == pObject->pItem)
        {
            const char* pszText = pObject->pItem->bExpanded ? GetText_140C56340({ "ChronicleCollapseListEntry", 0x1a })
                                                           : GetText_140C56340({ "ChronicleExpandListEntry", 0x18 });
            String_1400357E0 tText;
            sub_000000014005CDB0(&tText, pszText, Length_140C56340(pszText));
            sub_00000001406013D0(pWidget, 0, tText);
        }
        else
            sub_00000001406016E0((Handler_1406016E0*)pWidget, 0);
    }
}
