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
struct Screen_1401B4240
{
    char _unk0x00[0x440];
    Widget* pWidget;            // 0x440
};
extern int g_0000000141DEBE64;   // 0x0000000141DEBE64
extern int g_0000000141DEBE6C;   // 0x0000000141DEBE6C
struct Unit;
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is 95032's
inline Unit* CLIENT_FindUnit(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}
struct Object_14019AE10;
void sub_00000001401B1270(Object_14019AE10* pObject);   // 0x00000001401B1270
struct Handler_1406016E0;
void sub_00000001406016E0(Handler_1406016E0* pThis, int nValue);   // 0x00000001406016E0
Widget* sub_0000000140156960();   // 0x0000000140156960
void sub_00000001406013D0(Widget* pWidget, int nIndex, const String_1400357E0& tText);   // 0x00000001406013D0
// iblis: differs the text object, whose first two fields are the view that the definition reads

inline unsigned long long Length_1401B4240(const char* psz)
{
    if (*psz)
        return strlen(psz);
    return 0;
}

// Shows "Upgrade" as prompt 2 of the screen's controller prompts while an item is held by the panel's mode 2; removes it
// otherwise.
// 0x00000001401B4240
void sub_00000001401B4240(Object_14019AE10* pObject)
{
    sub_00000001401B1270(pObject);
    Screen_1401B4240* pScreen = (Screen_1401B4240*)sub_0000000140156960();
    if (pScreen)
    {
        Widget* pWidget = pScreen->pWidget;
        if (pWidget)
        {
            if (g_0000000141DEBE64 == 2 && CLIENT_FindUnit(g_0000000141DEBE6C, 4))
            {
                StringView_1401A9400 tName = { "Upgrade", 0x7 };
                const char* pszText = (const char*)sub_0000000140477D70(&tName);
                String_1400357E0 tText;
                sub_000000014005CDB0(&tText, pszText, Length_1401B4240(pszText));
                sub_00000001406013D0(pWidget, 2, tText);
            }
            else
            {
                sub_00000001406016E0((Handler_1406016E0*)pWidget, 2);
            }
        }
    }
}
