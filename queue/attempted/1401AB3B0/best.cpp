#include <emmintrin.h>
extern "C" unsigned long long __cdecl strlen(const char* szText);
#pragma intrinsic(strlen)
typedef unsigned long long size_t;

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

// A formatted string: data, size and capacity, with the top bit set when the storage is not owned.
struct Text_140CB1730
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity;               // 0x10
    char aBuffer[0x108];                        // 0x18

    ~Text_140CB1730()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pMemory = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            pAllocator->pVtbl->Free(pAllocator, pMemory);
        }
    }
};

struct StringView_1401EB9D0
{
    const char* pData;
    unsigned long long nSize;
    StringView_1401EB9D0(const char* szText) : pData(szText)
    {
        unsigned long long nLength = 0;
        if (*szText)
            nLength = strlen(szText);
        nSize = nLength;
    }
};

struct D2MonsterDataStrc
{
    char _unk0x00[0x20];
    unsigned char nUMods[9];                    // 0x20
};

struct D2UnitStrc
{
    int dwUnitType;                             // 0x00
    int dwClassId;                              // 0x04
    char _unk0x08[0x8];
    D2MonsterDataStrc* pMonsterData;            // 0x10
};

Text_140CB1730 sub_00000001401AAD70(bool bValue, const void* pArgs, int nCount, int nFlags, const char* pSuffix);   // 0x00000001401AAD70
void* sub_00000001404C3C50(const StringView_1401EB9D0* pName);   // 0x00000001404C3C50
int sub_00000001406CEC80(int nMode);   // 0x00000001406CEC80
unsigned long long sub_0000000140BC5F20(char* szDest, unsigned long long nSize, const char* szSource);   // 0x0000000140BC5F20

// Selects a font and restores the previous one when it goes out of scope.
struct Font_1401AB3B0
{
    int nOldFont;
    Font_1401AB3B0(int nFont) : nOldFont(sub_00000001406CEC80(nFont)) {}
    ~Font_1401AB3B0() { sub_00000001406CEC80(nOldFont); }
};

extern const char g_00000001415F6C40[];   // 0x00000001415F6C40
extern char g_0000000141ECE300[0x100];    // 0x0000000141ECE300

// The text behind the last "[xx]" tag, or the whole text when it has none.
inline unsigned long long FindLast(const char* p, unsigned long long n) { while (n && p[n] != ']') --n; return n; }
inline unsigned long long FindLastR(const char* p, unsigned long long n) { for (; n; --n) if (p[n] == ']') return n; return 0; }
inline const char* SkipTag(const char* szText)
{
    unsigned long long n = strlen(szText); n = FindLast(szText, n); if (szText[n] == ']' && (unsigned long long)n >= 3 && szText[n - 3] == '[') szText = szText + 1 + n; return szText;
}
inline const char* Name_1401AB3B0(const char* szName)
{
    const char* szText = g_00000001415F6C40; if (szName && *szName) szText = SkipTag((const char*)sub_00000001404C3C50(&StringView_1401EB9D0(szName))); return szText;
}

inline int Keep(int n) { return _mm_cvtsi128_si32(_mm_cvtsi32_si128(n)); }
inline int GetClassId(D2UnitStrc* p) { unsigned int n; if (!p) n = 0xFFFFFFFF; else n = p->dwClassId; return (int)n; }
inline bool IsAncient(D2UnitStrc* pUnit) { const unsigned short n = (unsigned short)GetClassId(pUnit); return n >= 0x2C0 && n <= 0x2C5; }
inline unsigned char* GetUMods(D2UnitStrc* p) { if (!p->pMonsterData) return nullptr; return p->pMonsterData->nUMods; }
// Builds a monster's display name into g_0000000141ECE300: the localized string named szName (from its closing "[xx]"
// tag on, when it has one), with the unique-monster modifiers in front for a monster that has them.
// Returns whether a name was written.
// 0x00000001401AB3B0
bool sub_00000001401AB3B0(D2UnitStrc* pUnit, void* pUnused, const char* szName)
{
    g_0000000141ECE300[0] = 0;
    Font_1401AB3B0 tFont(6);
    const char* szText = Name_1401AB3B0(szName);

    bool bResult;
    if (IsAncient(pUnit))
    {
        sub_0000000140BC5F20(g_0000000141ECE300, 0x100, szText);
        bResult = true;
    }
    else if (pUnit && pUnit->dwUnitType == 1 && GetUMods(pUnit))
    {
        Text_140CB1730 tMods = sub_00000001401AAD70(false, GetUMods(pUnit), 9, 4, szText);
        sub_0000000140BC5F20(g_0000000141ECE300, 0x100, szText);
        sub_0000000140BC5F20(g_0000000141ECE300, 0x100, tMods.pData);
        bResult = true;
    }
    else
        bResult = false;
    return bResult;
}
