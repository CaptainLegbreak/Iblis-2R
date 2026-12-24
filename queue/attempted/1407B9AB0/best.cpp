#include <intrin.h>

struct Registry_1407B9AB0;

struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[16];               // 0x18

    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    String_1400357E0& operator=(const String_1400357E0& s)
    {
        if (this != &s)
            assign(s.pData, s.nSize);
        return *this;
    }
};

// A name for each of the game's modes that differs from the default one.
struct Component_1407C2F60
{
    unsigned int dwModes;                      // 0x00
    String_1400357E0 sName;                    // 0x08
    char a30[0x90];
};
struct Component_1407C2D70
{
    String_1400357E0 sName;                    // 0x00
};
struct Float3_1407B9AB0 { float x, y, z; };
inline __m128 Load(const Float3_1407B9AB0& v)
{
    const __m128 xy = _mm_castpd_ps(_mm_load_sd((const double*)&v.x));
    const __m128 z = _mm_load_ss(&v.z);
    return _mm_movelh_ps(xy, z);
}
struct Bounds_1407B9AB0
{
    __m128 vMin;
    __m128 vMax;
};
// The bounds twice: as they are and as they were.
struct Component_1407B9C70
{
    Bounds_1407B9AB0 tNow;                     // 0x00
    Bounds_1407B9AB0 tBefore;                  // 0x20
};

struct Reader_14067F590 { void* pReader; ~Reader_14067F590() {} };
struct Value_14067F590 { const void* pValue;  };
Component_1407C2D70& sub_00000001407C2D70(Registry_1407B9AB0& tRegistry, unsigned int nEntity, Reader_14067F590 tReader, const Value_14067F590& tValue);   // 0x00000001407C2D70
void sub_00000001407C3170(Registry_1407B9AB0* pRegistry, unsigned int nEntity);   // 0x00000001407C3170
Component_1407B9C70& sub_00000001407B9C70(Registry_1407B9AB0& tRegistry, unsigned int nEntity);   // 0x00000001407B9C70
// EnTT storage: a paged sparse set of entities with one component per entity.
struct Pool_1407C2F60
{
    void* pVtbl;                                // 0x00
    unsigned int** ppPages;                     // 0x08
    unsigned int** ppPagesEnd;                  // 0x10
    char a18[0x20];
    Component_1407C2F60* pValues;               // 0x38

    bool Contains(unsigned int n) const
    {
        const unsigned long long nPage = (n >> 8) & 0xFFF;
        return nPage < (unsigned long long)(ppPagesEnd - ppPages) && ppPages[nPage] && (ppPages[nPage][n & 0xFF] & 0xFFFFF) != 0xFFFFF;
    }
    Component_1407C2F60* TryGet(unsigned int n) { return Contains(n) ? &pValues[ppPages[(n >> 8) & 0xFFF][n & 0xFF]] : nullptr; }
};
Pool_1407C2F60& sub_00000001407C2F60(Registry_1407B9AB0& tRegistry);   // 0x00000001407C2F60

struct Kind_140476A80 { char aData[0xA8]; };
extern Kind_140476A80 g_0000000141D3AA98[];   // 0x0000000141D3AA98
extern int g_0000000141CF2414;   // 0x0000000141CF2414
unsigned int sub_0000000140476A80(Kind_140476A80* pKind);   // 0x0000000140476A80

struct sub_00000001408909E0_Entry
{
    unsigned int nKey;                         // 0x00
    Float3_1407B9AB0 vMin;                     // 0x04
    Float3_1407B9AB0 vMax;                     // 0x10
    char a1C[0x10];
    sub_00000001408909E0_Entry* At(int n) { return (sub_00000001408909E0_Entry*)((char*)this + n); }
};
struct sub_00000001408909E0_Table
{
    unsigned int nCount;                       // 0x00
    int nOffset;                               // 0x04

    sub_00000001408909E0_Entry* begin() { return (sub_00000001408909E0_Entry*)((char*)&nOffset + nOffset); }
    sub_00000001408909E0_Entry* end() { return (sub_00000001408909E0_Entry*)((char*)this + (nCount * sizeof(sub_00000001408909E0_Entry) + 4) + nOffset); }
};
sub_00000001408909E0_Entry* sub_00000001408909E0(sub_00000001408909E0_Table* pTable, unsigned int nKey);   // 0x00000001408909E0
struct Instance_14152C930
{
    char a00[0x160A0];
    sub_00000001408909E0_Table* pBounds;       // 0x160A0
};
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880

unsigned int sub_00000001400C5D90(const char* szText, unsigned int nHash);   // 0x00000001400C5D90
static inline unsigned char ToLower(unsigned char c) { return (unsigned char)(c - 'A') <= 25 ? c + 32 : c; }
static inline unsigned int HashName(const char* szText, unsigned int nHash = 0x811C9DC5)
{
    return *szText ? sub_00000001400C5D90(szText + 1, (nHash ^ ToLower((unsigned char)*szText)) * 0x1000193) : nHash;
}
inline bool IsEmpty(const Bounds_1407B9AB0& t)
{
    return (_mm_movemask_ps(_mm_cmple_ps(t.vMin, t.vMax)) & 7) != 7;
}
inline Bounds_1407B9AB0 FindBounds(const String_1400357E0& sName)
{
    sub_00000001408909E0_Table* const& pTable = sub_00000001407EA880()->pBounds;
    sub_00000001408909E0_Entry* const pEntry = sub_00000001408909E0(pTable, HashName(sName.pData));
    if (pEntry != pTable->end())
        return { Load(pEntry->vMin), Load(pEntry->vMax) };
    return { _mm_set1_ps(3.402823466e+38f), _mm_set1_ps(-3.402823466e+38f) };
}

// Reads the entity's name component, puts the one of the current mode in its place, and adds the bounds listed for that name.
// 0x00000001407B9AB0
void sub_00000001407B9AB0(Registry_1407B9AB0& tRegistry, unsigned int nEntity, Reader_14067F590 tReader, const Value_14067F590& tValue)
{
    Component_1407C2D70& tName = sub_00000001407C2D70(tRegistry, nEntity, tReader, Value_14067F590(tValue));
    if (Component_1407C2F60* const pModes = sub_00000001407C2F60(tRegistry).TryGet(nEntity))
    {
        if (pModes->dwModes & sub_0000000140476A80(&g_0000000141D3AA98[(unsigned int)g_0000000141CF2414]))
            tName.sName = pModes->sName;
        sub_00000001407C3170(&tRegistry, nEntity);
    }
    const Bounds_1407B9AB0 tBounds = FindBounds(tName.sName);
    if (!IsEmpty(tBounds))
    {
        Component_1407B9C70& t = sub_00000001407B9C70(tRegistry, nEntity);
        t.tNow.vMin = t.tBefore.vMin = tBounds.vMin;
        t.tNow.vMax = t.tBefore.vMax = tBounds.vMax;
    }
}
