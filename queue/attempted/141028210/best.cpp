struct Index_141028210 { int nValue; };
extern Index_141028210 g_0000000141D38140;   // 0x0000000141D38140
// iblis: differs the "not found" index is an index object, not a plain int
struct Id_141028210 { int nValue; };
extern int g_0000000141EBB498;   // 0x0000000141EBB498
// iblis: differs only the 32-bit id is read here

struct Position_141028210
{
    float x, y, z;
};
struct Value_141028210
{
    int n0, n1, n2;
};
// A row of values nStride bytes apart.
template <class T> struct Span_141028210
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    T* End() const { return (T*)((char*)pData + (nStride ? nStride * nCount : (unsigned int)sizeof(T))); }
};
template <class T> inline T* Advance_141028210(T* p, unsigned int nStride) { return (T*)((char*)p + nStride); }

struct Entry_141028210
{
    char unk0x00[8];
    Id_141028210 nId;                           // 0x08
};
struct Table_141028210
{
    Entry_141028210* pEntries;                  // 0x00
    unsigned int nCount;                    // 0x08
};
struct Shape_141028210;
struct Resource_141028210
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual const Table_141028210* GetTable();      // 0x18
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void* GetTransforms();          // 0x50
};
struct Class_141028210
{
    char unk0x00[8];
    int nId;                                // 0x08
};
struct Descriptor_141028210
{
    void* pUnknown00;
    Class_141028210* pClass;                    // 0x08
    char unk0x10[0x10];
    const Shape_141028210* pShape;              // 0x20
    Resource_141028210* pResource;              // 0x28
};
struct Layer_141028210
{
    char unk0x00[0x18];
    Descriptor_141028210* pDescriptor;          // 0x18
};
struct Samplers_141028210
{
    Layer_141028210* pLayer;                    // 0x00
    void* pUnknown08;                       // 0x08
    Id_141028210* pIds;                         // 0x10
    unsigned int nCount;                    // 0x18
};

struct Range_141028210
{
    float fMin;                             // 0x00
    float fMax;                             // 0x04
    float fLimit;                           // 0x08
    int nField;                             // 0x0C
    int nFlag;                              // 0x10

    Range_141028210() {}
};

void sub_000000014102A460(Range_141028210* pRange, float fMin, float fMax);   // 0x000000014102A460
void sub_000000014102AF00(const Shape_141028210* pShape, const Position_141028210* pPoint, float fRadius, Range_141028210* pRange);   // 0x000000014102AF00
void sub_0000000141031D70(unsigned int nIndex, const Shape_141028210* pShape, int nField, void* pTransforms, Value_141028210* pOut);   // 0x0000000141031D70

inline Index_141028210 FindId_141028210(const Table_141028210* pTable, Id_141028210 nId)
{
    if (nId.nValue)
    {
        for (unsigned int i = 0; i < pTable->nCount; ++i)
        {
            if (nId.nValue == pTable->pEntries[i].nId.nValue)
                return Index_141028210{(int)i};
        }
    }
    return g_0000000141D38140;
}

// For each out value, clamps the radius to the bound's row, finds the shape point in that range and writes the
// selected field. Returns false when the sampler or its table entry is missing.
// 0x0000000141028210
bool sub_0000000141028210(Span_141028210<Value_141028210>* pOut, const Samplers_141028210* pSamplers, const Span_141028210<const Position_141028210>* pPositions, const Span_141028210<const float>* pRadii, const Span_141028210<const float>* pBounds, void* pUnused1, void* pUnused2, Id_141028210 nId)
{
    if (!pSamplers || !pSamplers->pLayer || !pSamplers->pUnknown08)
        return false;
    const Descriptor_141028210* pDescriptor = pSamplers->pLayer->pDescriptor;
    if (!pDescriptor)
        return false;
    if (g_0000000141EBB498 != pDescriptor->pClass->nId)
        return false;
    const Shape_141028210* pShape = pDescriptor->pShape;
    if (!pShape)
        return false;
    Resource_141028210* pResource = pDescriptor->pResource;
    void* pTransforms = pResource->GetTransforms();
    const Table_141028210* pTable = pResource->GetTable();
    Index_141028210 nIndex = FindId_141028210(pTable, nId);
    if (nIndex.nValue == g_0000000141D38140.nValue)
        return false;
    Value_141028210* pTo = pOut->pData;
    Value_141028210* const pEnd = pOut->End();
    const Position_141028210* pFrom = pPositions->pData;
    const float* pRadius = pRadii->pData;
    const float* pBound = pBounds->pData;
    while (pTo < pEnd)
    {
        Range_141028210 tRange;
        float fMax = *pRadius > *pBound ? *pRadius : *pBound;
        float fMin = *pRadius < *pBound ? *pRadius : *pBound;
        sub_000000014102A460(&tRange, fMin, fMax);
        sub_000000014102AF00(pShape, pFrom, fMax, &tRange);
        sub_0000000141031D70(nIndex.nValue, pShape, tRange.nField, pTransforms, pTo);
        ++pTo;
        pFrom = Advance_141028210(pFrom, pPositions->nStride);
        pRadius = Advance_141028210(pRadius, pRadii->nStride);
        pBound = Advance_141028210(pBound, pBounds->nStride);
    }
    return true;
}
