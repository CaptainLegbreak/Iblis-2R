#include <emmintrin.h>
extern "C" unsigned long long strlen(const char* pString);
#pragma intrinsic(strlen)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    String_1400357E0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000Full;
        pData[0] = 0;
    }
    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    bool empty() const { return nSize == 0; }
    const char* c_str() const { return pData; }
};
String_1400357E0* sub_000000014005ECC0(String_1400357E0* pString, const char* pFormat, ...);   // 0x000000014005ECC0
void* sub_0000000140084AD0(void* pThis, const char* szFormat, ...);   // 0x0000000140084AD0

struct StringView_1401A9400
{
    const char* pData;          // 0x00
    unsigned long long nSize;   // 0x08
};
void* sub_0000000140477D70(const StringView_1401A9400* pName);   // 0x0000000140477D70

inline unsigned long long Length_1401B38A0(const char* psz)
{
    if (*psz)
        return strlen(psz);
    return 0;
}
__forceinline const char* GetText_1401B38A0(StringView_1401A9400 tName)
{
    return (const char*)sub_0000000140477D70(&tName);
}
inline void Assign_1401B38A0(String_1400357E0& tString, const char* psz)
{
    tString.assign(psz, Length_1401B38A0(psz));
}

struct Settings_077F30
{
    char pad000[0x5C];
    unsigned char n5C;                      // 0x05C
};
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448
extern bool g_0000000141DDF000[];   // 0x0000000141DDF000
inline bool IsFeatureEnabled(int nId) { return g_0000000141DDF000[nId]; }
// Bit nKind of the flags that belong to mode 1, 2 or 3.
inline bool IsModeFlagSet_1401B38A0(unsigned char nMode, int nKind)
{
    // non-original: the four flags are written as one vector, as the original stores them
    unsigned int a[4];
    _mm_storeu_si128((__m128i*)a, _mm_setr_epi32(0, 0, 1, 15));
    if (nMode < 1 || nMode > 3)
        return false;
    return (a[nMode] >> nKind) & 1;
}

struct Unit;
struct ItemData_1401B38A0
{
    char pad00[0x9C];
    unsigned char nBulkCount;               // 0x9C
};
struct Item_1401B38A0
{
    int nType;                              // 0x00
    int nClassId;                           // 0x04
    char pad08[0x10 - 0x08];
    ItemData_1401B38A0* pItemData;          // 0x10
};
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
Unit* sub_000000014006B290(unsigned int nPlace);   // 0x000000014006B290
extern int g_PlayerIndex;   // 0x0000000141DD2314
bool sub_000000014013EB00(Unit* pUnit);   // 0x000000014013EB00
struct Tooltip_1401B38A0;
Unit* sub_00000001401B10E0(Tooltip_1401B38A0* pTooltip, int nIndex);   // 0x00000001401B10E0
// iblis: differs this file's own view of the tooltip and the unit
int sub_00000001400AE610(Unit* p);   // 0x00000001400AE610
extern int g_0000000141DEBBA8;   // 0x0000000141DEBBA8
// non-original: noalias, because the link had the body and saw that it changes nothing the caller reads
__declspec(noalias) bool UI_HasAdvancedStashRegistrationForItemClass(unsigned int nClass);   // 0x000000014013E600
bool sub_000000014013D030(Unit* pItem);   // 0x000000014013D030

struct Tooltip_1401B38A0
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual bool IsForController();         // slot 35
    char pad008[0x5C4 - 0x8];
    int nUnitId;                            // 0x5C4
    int nUnitType;                          // 0x5C8

    Unit* GetUnit() const
    {
        Unit* pUnit = nullptr;
        if (nUnitId != -1 || nUnitType != 6)
            pUnit = CLIENT_FindUnit(nUnitId, nUnitType);
        return pUnit;
    }
    String_1400357E0 GetMovePrompt();
};

inline unsigned char GetMaxBulk() { return 3; }
inline const unsigned char& Min_1401B38A0(const unsigned char& a, const unsigned char& b) { return b < a ? b : a; }

// The controller prompt for moving the item under the tooltip: to the advanced stash, or into the cube, one or several at a time.
// 0x00000001401B38A0
String_1400357E0 Tooltip_1401B38A0::GetMovePrompt()
{
    String_1400357E0 tResult;
    Unit* pOwner = GetUnit();
    Unit* pPlayer = sub_000000014006B290(g_PlayerIndex);
    const bool bController = IsForController();
    const bool bUsable = pOwner == pPlayer || sub_000000014013EB00(pOwner) || bController;
    Unit* pItem = sub_00000001401B10E0(this, 0);
    if (pItem && !sub_00000001400AE610(pItem) && g_0000000141DEBBA8 != 5 && bUsable)
    {
        String_1400357E0 tHold;
        if (IsFeatureEnabled(24))
        {
            if (!bController)
            {
                if (IsModeFlagSet_1401B38A0(g_0000000141D22448->n5C, 1) && UI_HasAdvancedStashRegistrationForItemClass(((Item_1401B38A0*)pItem)->nClassId))
                    Assign_1401B38A0(tResult, GetText_1401B38A0({ "ControllerPromptItemMoveToAdvancedStash", 0x27 }));
            }
            else if (sub_000000014013D030(pItem))
            {
                const unsigned char nCount = ((Item_1401B38A0*)pItem)->pItemData->nBulkCount;
                if (nCount > 0)
                {
                    Assign_1401B38A0(tResult, GetText_1401B38A0({ "ControllerPromptItemMoveToHoradricCube", 0x26 }));
                    if (nCount > 1)
                    {
                        const unsigned char nMove = Min_1401B38A0(GetMaxBulk(), nCount);
                        sub_0000000140084AD0(&tHold, GetText_1401B38A0({ "ControllerPromptItemBulkMove", 0x1C }), nMove);
                    }
                }
            }
        }
        if (!tHold.empty())
        {
            {
                const char* pszHold = tHold.c_str();
                const char* pszText = GetText_1401B38A0({ "ControllerPromptHoldFormatString", 0x20 });
                sub_000000014005ECC0(&tResult, pszText, pszHold);
            }
        }
    }
    return tResult;
}
