// Finds the entity a light belongs to (searching on from the last hit), gives it a light component and fills that in from the
// description; the light's transform is then followed or left alone, as the description asks.
#include <intrin.h>
struct Registry_1405375E0;
struct Registry_1405351B0;
struct Component_1407F0810;
Component_1407F0810* sub_00000001407F0810(Registry_1405375E0* pRegistry, unsigned int nEntity);   // 0x00000001407F0810
void sub_00000001405111E0(Registry_1405351B0* pRegistry, unsigned int nEntity);   // 0x00000001405111E0
unsigned long long sub_00000001405353A0(Registry_1405351B0* pRegistry, unsigned int nEntity);   // 0x00000001405353A0

struct Vec2_140898180
{
    float x, y;
    Vec2_140898180(float fX, float fY) : x(fX), y(fY) {}
    Vec2_140898180& operator=(const Vec2_140898180& t) { const float a = t.x, b = t.y; x = a; y = b; return *this; }
};
struct Component_1407F0810
{
    __m128 vPosition;                       // 0x00
    Vec2_140898180 v10;              // 0x10
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    char pad20[0x0C];
    float f2C;                              // 0x2C
    unsigned int nTarget;                   // 0x30
    int n34;                                // 0x34
    char pad38[0x08];
    float f40;                              // 0x40
    int n44;                                // 0x44
};
struct Source_140898180
{
    float fX, fY, fZ;                       // 0x00
    int n0C;                                // 0x0C
    float f10;                              // 0x10
    int n14;                                // 0x14
    float f18;                              // 0x18
    float f1C;                              // 0x1C
    bool b20;                               // 0x20
};

static __forceinline __m128 Set4(float x, float y, float z, float w)
{
    __m128 v;
    v.m128_f32[0] = x;
    v.m128_f32[1] = y;
    v.m128_f32[2] = z;
    v.m128_f32[3] = w;
    return v;
}

struct Entry_140898180
{
    unsigned int nKey;                      // 0x00
    unsigned int nEntity;                   // 0x04
};
struct Span_140898180
{
    Entry_140898180* pData;                 // 0x00
    unsigned long long nSize;               // 0x08

    Entry_140898180* begin() const { return pData; }
    Entry_140898180* end() const { return pData + nSize; }
};
// Which entity each key stands for.
struct Table_140898180
{
    void* pUnk00;                           // 0x00
    void* pRegistry;                        // 0x08
    Entry_140898180* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_140898180* End() const { return pEntries + nEntries; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_140898180* Circular(Entry_140898180* pBegin, Entry_140898180* pEnd, Entry_140898180* pHint, unsigned int nKey, const Table_140898180* pTable)
{
    Entry_140898180* p = pHint;
    do
    {
        if (p == pEnd)
        {
            p = pBegin;
            while (p != pHint)
            {
                if (p->nKey == nKey)
                    return p;
                ++p;
            }
            return pTable->End();
        }
        if (p->nKey == nKey)
            break;
        ++p;
    } while (true);
    return p;
}

// Fills in the entity's light from the description.
struct Apply_140898180
{
    Table_140898180* pTable;                // 0x00

    void operator()(unsigned int nEntity, const Source_140898180& tFrom, Component_1407F0810& tTo) const
    {
        tTo.vPosition = Set4(tFrom.fX, tFrom.fY, tFrom.fZ, 1.0f);
        tTo.n18 = tFrom.n0C;
        tTo.nTarget = nEntity;
        if (tFrom.b20)
        {
            Registry_1405351B0* const pRegistry = (Registry_1405351B0*)pTable->pRegistry;
            tTo.n1C = 0;
            sub_00000001405111E0(pRegistry, nEntity);
        }
        else
        {
            Registry_1405351B0* const pRegistry = (Registry_1405351B0*)pTable->pRegistry;
            tTo.n1C = -1;
            sub_00000001405353A0(pRegistry, nEntity);
        }
        const int nKind = tFrom.n14;
        tTo.n34 = nKind;
        const int nFlags = tFrom.n14;
        tTo.n44 = nFlags;
        tTo.v10 = Vec2_140898180(tFrom.f18, tFrom.f1C);
        tTo.f40 = tFrom.f10;
        tTo.f2C = 0.0f;
        switch (nKind)
        {
        case 10:
        case 74:
            tTo.f2C = 1.0f;
        }
        if (nKind & 8)
            tTo.n44 = nFlags & ~8;
        // non-original, no code: an empty loop; it leaves the padding before the epilogue that the original has
        for (int nOnce = 1; nOnce; --nOnce) {}
    }
};
struct Visitor_140898180
{
    Table_140898180* pTable;                // 0x00
    Entry_140898180** ppHint;               // 0x08
    const Apply_140898180* pApply;          // 0x10

    void sub_0000000140898180(unsigned int nKey, const Source_140898180& tFrom) const;   // 0x0000000140898180
};

// 0x0000000140898180
void Visitor_140898180::sub_0000000140898180(unsigned int nKey, const Source_140898180& tFrom) const
{
    Table_140898180* const p = pTable;
    const Span_140898180& t = reinterpret_cast<const Span_140898180&>(p->pEntries);
    Entry_140898180* const pHint = *ppHint;
    Entry_140898180* const pFirst = t.begin();
    Entry_140898180* const pEntry = Circular(pFirst, t.end(), pHint, nKey, p);
    if (pEntry != t.end())
    {
        *ppHint = pEntry;
        Registry_1405375E0* const pRegistry = (Registry_1405375E0*)pTable->pRegistry;
        const unsigned int nEntity = pEntry->nEntity;
        (*pApply)(nEntity, tFrom, *sub_00000001407F0810((Registry_1405375E0*)pRegistry, nEntity));
    }
}
