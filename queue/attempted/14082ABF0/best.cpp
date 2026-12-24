#include <intrin.h>

struct Registry_14082ABF0;

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[16];               // 0x18

    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
    String_140035890& operator=(const String_140035890& s)
    {
        if (this != &s)
            assign(s.pData, s.nSize);
        return *this;
    }
};

// A name for each of the game's modes that differs from the default one.
struct Component_1408340A0
{
    unsigned int dwModes;                      // 0x00
    String_140035890 sName;                    // 0x08
    char a30[0x90];
};
struct Component_140833EB0
{
    String_140035890 sName;                    // 0x00
};
struct Float3_14082ABF0 { float x, y, z; };
inline __m128 Load(const Float3_14082ABF0& v)
{
    const __m128 xy = _mm_castpd_ps(_mm_load_sd((const double*)&v.x));
    const __m128 z = _mm_load_ss(&v.z);
    return _mm_movelh_ps(xy, z);
}
struct Bounds_14082ABF0
{
    __m128 vMin;
    __m128 vMax;
};
// The bounds twice: as they are and as they were.
struct Component_14082ADB0
{
    Bounds_14082ABF0 tNow;                     // 0x00
    Bounds_14082ABF0 tBefore;                  // 0x20
};

struct Reader_1406EF1C0 { void* pReader; ~Reader_1406EF1C0() {} };
struct Value_1406EF1C0 { const void* pValue;  };
Component_140833EB0& sub_0000000140833EB0(Registry_14082ABF0& tRegistry, unsigned int nEntity, Reader_1406EF1C0 tReader, const Value_1406EF1C0& tValue);   // 0x0000000140833EB0
void sub_00000001408342B0(Registry_14082ABF0* pRegistry, unsigned int nEntity);   // 0x00000001408342B0
Component_14082ADB0& sub_000000014082ADB0(Registry_14082ABF0& tRegistry, unsigned int nEntity);   // 0x000000014082ADB0
// EnTT storage: a paged sparse set of entities with one component per entity.
struct Pool_1408340A0
{
    void* pVtbl;                                // 0x00
    unsigned int** ppPages;                     // 0x08
    unsigned int** ppPagesEnd;                  // 0x10
    char a18[0x20];
    Component_1408340A0* pValues;               // 0x38

    bool Contains(unsigned int n) const
    {
        const unsigned long long nPage = (n >> 8) & 0xFFF;
        return nPage < (unsigned long long)(ppPagesEnd - ppPages) && ppPages[nPage] && (ppPages[nPage][n & 0xFF] & 0xFFFFF) != 0xFFFFF;
    }
    Component_1408340A0* TryGet(unsigned int n) { return Contains(n) ? &pValues[ppPages[(n >> 8) & 0xFFF][n & 0xFF]] : nullptr; }
};
Pool_1408340A0& sub_00000001408340A0(Registry_14082ABF0& tRegistry);   // 0x00000001408340A0

struct Kind_1404C2950 { char aData[0xA8]; };
extern Kind_1404C2950 g_0000000141E29D18[];   // 0x0000000141E29D18
extern int g_0000000141DE1624;   // 0x0000000141DE1624
unsigned int sub_00000001404C2950(Kind_1404C2950* pKind);   // 0x00000001404C2950

struct sub_0000000140901F80_Entry
{
    unsigned int nKey;                         // 0x00
    Float3_14082ABF0 vMin;                     // 0x04
    Float3_14082ABF0 vMax;                     // 0x10
    char a1C[0x10];
    sub_0000000140901F80_Entry* At(int n) { return (sub_0000000140901F80_Entry*)((char*)this + n); }
};
struct sub_0000000140901F80_Table
{
    unsigned int nCount;                       // 0x00
    int nOffset;                               // 0x04

    sub_0000000140901F80_Entry* begin() { return (sub_0000000140901F80_Entry*)((char*)&nOffset + nOffset); }
    sub_0000000140901F80_Entry* end() { return (sub_0000000140901F80_Entry*)((char*)this + (nCount * sizeof(sub_0000000140901F80_Entry) + 4) + nOffset); }
};
sub_0000000140901F80_Entry* sub_0000000140901F80(sub_0000000140901F80_Table* pTable, unsigned int nKey);   // 0x0000000140901F80
struct Instance_1415BB0D0
{
    char a00[0x160A0];
    sub_0000000140901F80_Table* pBounds;       // 0x160A0
};
Instance_1415BB0D0* sub_000000014085BA30();   // 0x000000014085BA30

unsigned int sub_00000001400DD590(const char* szText, unsigned int nHash);   // 0x00000001400DD590
static inline unsigned char ToLower(unsigned char c) { return (unsigned char)(c - 'A') <= 25 ? c + 32 : c; }
static inline unsigned int HashName(const char* szText, unsigned int nHash = 0x811C9DC5)
{
    return *szText ? sub_00000001400DD590(szText + 1, (nHash ^ ToLower((unsigned char)*szText)) * 0x1000193) : nHash;
}
inline bool IsEmpty(const Bounds_14082ABF0& t)
{
    return (_mm_movemask_ps(_mm_cmple_ps(t.vMin, t.vMax)) & 7) != 7;
}
inline Bounds_14082ABF0 FindBounds(const String_140035890& sName)
{
    sub_0000000140901F80_Table* const& pTable = sub_000000014085BA30()->pBounds;
    sub_0000000140901F80_Entry* const pEntry = sub_0000000140901F80(pTable, HashName(sName.pData));
    if (pEntry != pTable->end())
        return { Load(pEntry->vMin), Load(pEntry->vMax) };
    return { _mm_set1_ps(3.402823466e+38f), _mm_set1_ps(-3.402823466e+38f) };
}

// Reads the entity's name component, puts the one of the current mode in its place, and adds the bounds listed for that name.
// 0x000000014082ABF0
void sub_000000014082ABF0(Registry_14082ABF0& tRegistry, unsigned int nEntity, Reader_1406EF1C0 tReader, const Value_1406EF1C0& tValue)
{
    Component_140833EB0& tName = sub_0000000140833EB0(tRegistry, nEntity, tReader, Value_1406EF1C0(tValue));
    if (Component_1408340A0* const pModes = sub_00000001408340A0(tRegistry).TryGet(nEntity))
    {
        if (pModes->dwModes & sub_00000001404C2950(&g_0000000141E29D18[(unsigned int)g_0000000141DE1624]))
            tName.sName = pModes->sName;
        sub_00000001408342B0(&tRegistry, nEntity);
    }
    const Bounds_14082ABF0 tBounds = FindBounds(tName.sName);
    if (!IsEmpty(tBounds))
    {
        Component_14082ADB0& t = sub_000000014082ADB0(tRegistry, nEntity);
        t.tNow.vMin = t.tBefore.vMin = tBounds.vMin;
        t.tNow.vMax = t.tBefore.vMax = tBounds.vMax;
    }
}
