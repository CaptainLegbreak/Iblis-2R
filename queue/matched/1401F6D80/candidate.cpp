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
struct Screen_1401F6D80
{
    char _unk0x00[0x440];
    Widget* pWidget;            // 0x440
};
extern int g_0000000141EDB0CC;   // 0x0000000141EDB0CC
extern int g_0000000141EDB0D4;   // 0x0000000141EDB0D4
struct Unit;
Unit* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30
void sub_00000001401F3A70();   // 0x00000001401F3A70
struct Handler_140670F90;
void sub_0000000140670F90(Handler_140670F90* pThis, int nValue);   // 0x0000000140670F90
Widget* sub_000000014018B0C0();   // 0x000000014018B0C0
void sub_0000000140670C80(Widget* pWidget, int nIndex, const String_140035890& tText);   // 0x0000000140670C80

inline unsigned long long Length_1401F6D80(const char* psz)
{
    if (*psz)
        return strlen(psz);
    return 0;
}

// Shows "Upgrade" as prompt 2 of the screen's controller prompts while an item is held by the panel's mode 2; removes it
// otherwise.
// 0x00000001401F6D80
void sub_00000001401F6D80()
{
    sub_00000001401F3A70();
    Screen_1401F6D80* pScreen = (Screen_1401F6D80*)sub_000000014018B0C0();
    if (pScreen)
    {
        Widget* pWidget = pScreen->pWidget;
        if (pWidget)
        {
            if (g_0000000141EDB0CC == 2 && sub_000000014006DD30(g_0000000141EDB0D4, 4))
            {
                StringView_1401EB9D0 tName = { "Upgrade", 0x7 };
                const char* pszText = (const char*)sub_00000001404C3C50(&tName);
                String_140035890 tText;
                sub_000000014005CDA0(&tText, pszText, Length_1401F6D80(pszText));
                sub_0000000140670C80(pWidget, 2, tText);
            }
            else
            {
                sub_0000000140670F90((Handler_140670F90*)pWidget, 2);
            }
        }
    }
}
