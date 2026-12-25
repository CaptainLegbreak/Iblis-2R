#include <emmintrin.h>
// 0x000000014011AA00  may the unit be used here: true unless one of the active rules matches it (a matching rule
// with a zero limit blocks at once; otherwise only when nothing else matched)
struct Settings_077F30
{
    char pad0[0x5C];
    unsigned char n5C;                      // 0x5C
};
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448
// The body of 0x000000014029CAF0's sibling, inline here: bit 3 of the flags that belong to mode 1, 2 or 3.
inline bool IsModeFlagSet_14011AA00(unsigned char nMode, int nKind)
{
    // non-original: the four flags are written as one vector, as the original stores them
    unsigned int a[4];
    _mm_storeu_si128((__m128i*)a, _mm_setr_epi32(0, 0, 1, 15));
    if (nMode < 1 || nMode > 3)
        return false;
    return (a[nMode] >> nKind) & 1;
}

struct Unit;
struct D2UnitStrc;
struct Record_14011AA00
{
    char pad000[0x13A];
    bool bExempt;                       // 0x13A
};
struct ObjectSpawn_140119710
{
    void* p00;                          // 0x00
    Record_14011AA00* pRecord;          // 0x08
    void* p10;
    void* p18;
    void* p20;

    explicit ObjectSpawn_140119710(D2UnitStrc* pUnit);   // 0x0000000140119710
};
struct Rule_14011AA00
{
    bool bActive;                       // 0x00
    char pad01[0x30 - 0x01];
    int nLimit;                         // 0x30
    char pad34[0x108 - 0x34];
};
struct Rules_14011AA00
{
    Rule_14011AA00* pData;              // 0x00
    unsigned long long nCount;          // 0x08
};
struct Owner_14011AA00;

Rules_14011AA00* sub_000000014011A390(Owner_14011AA00* pOwner);                  // 0x000000014011A390
// iblis: differs the same object seen through this vector element
bool sub_0000000140119940(Rule_14011AA00* pRule, ObjectSpawn_140119710* pInfo);         // 0x0000000140119940

// 0x000000014011AA00
bool sub_000000014011AA00(Owner_14011AA00* pOwner, Unit* pUnit)
{
    if (!pUnit || !IsModeFlagSet_14011AA00(g_0000000141D22448->n5C, 3))
        return true;
    Rules_14011AA00* pRules = sub_000000014011A390(pOwner);
    if (!pRules->nCount)
        return true;
    ObjectSpawn_140119710 tInfo(reinterpret_cast<D2UnitStrc*>(pUnit));
    if (tInfo.pRecord->bExempt)
        return true;
    bool bMatched = false;
    for (Rule_14011AA00* pRule = pRules->pData, *pEnd = pRule + pRules->nCount; pRule != pEnd; ++pRule)
    {
        if (!pRule->bActive)
            continue;
        if (bMatched && pRule->nLimit)
            continue;
        if (sub_0000000140119940(pRule, &tInfo))
        {
            if (!pRule->nLimit)
                return true;
            bMatched = true;
        }
    }
    return !bMatched;
}
