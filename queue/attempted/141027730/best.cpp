struct Index_141027730 { int nValue; };
extern Index_141027730 g_0000000141D38140;   // 0x0000000141D38140
// iblis: differs the "not found" index is an index object, not a plain int
struct Id_141027730 { int nValue; };
extern int g_0000000141EBB498;   // 0x0000000141EBB498
// iblis: differs only the 32-bit id is read here

struct Position_141027730
{
    float x, y, z;
};
struct Value_141027730
{
    int n0;
};
// A row of values nStride bytes apart.
template <class T> struct Span_141027730
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    T* End() const { return (T*)((char*)pData + (nStride ? nStride * nCount : (unsigned int)sizeof(T))); }
};
template <class T> inline T* Advance_141027730(T* p, unsigned int nStride) { return (T*)((char*)p + nStride); }

struct Entry_141027730
{
    char unk0x00[8];
    Id_141027730 nId;                           // 0x08
};
struct Table_141027730
{
    Entry_141027730* pEntries;                  // 0x00
    unsigned int nCount;                    // 0x08
};
struct Shape_141027730;
struct Resource_141027730
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual const Table_141027730* GetTable();      // 0x18
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void* GetTransforms();          // 0x50
};
struct Class_141027730
{
    char unk0x00[8];
    int nId;                                // 0x08
};
struct Descriptor_141027730
{
    void* pUnknown00;
    Class_141027730* pClass;                    // 0x08
    char unk0x10[0x10];
    const Shape_141027730* pShape;              // 0x20
    Resource_141027730* pResource;              // 0x28
};
struct Layer_141027730
{
    char unk0x00[0x18];
    Descriptor_141027730* pDescriptor;          // 0x18
};
struct Samplers_141027730
{
    Layer_141027730* pLayer;                    // 0x00
    void* pUnknown08;                       // 0x08
    Id_141027730* pIds;                         // 0x10
    unsigned int nCount;                    // 0x18
};

struct Range_141027730
{
    float fMin;                             // 0x00
    float fMax;                             // 0x04
    float fLimit;                           // 0x08
    int nField;                             // 0x0C
    int nFlag;                              // 0x10

    Range_141027730() {}
};

void sub_000000014102A460(Range_141027730* pRange, float fMin, float fMax);   // 0x000000014102A460
void sub_000000014102AF00(const Shape_141027730* pShape, const Position_141027730* pPoint, float fRadius, Range_141027730* pRange);   // 0x000000014102AF00
void sub_00000001410320A0(unsigned int nIndex, const Shape_141027730* pShape, int nField, void* pTransforms, Value_141027730* pOut);   // 0x00000001410320A0

inline Index_141027730 FindId_141027730(const Table_141027730* pTable, Id_141027730 nId)
{
    if (nId.nValue)
    {
        for (unsigned int i = 0; i < pTable->nCount; ++i)
        {
            if (nId.nValue == pTable->pEntries[i].nId.nValue)
                return Index_141027730{(int)i};
        }
    }
    return g_0000000141D38140;
}

// For each out value, clamps the radius to the bound's row, finds the shape point in that range and writes the
// selected field. Returns false when the sampler or its table entry is missing.
// 0x0000000141027730
bool sub_0000000141027730(Span_141027730<Value_141027730>* pOut, const Samplers_141027730* pSamplers, const Span_141027730<const Position_141027730>* pPositions, const Span_141027730<const float>* pRadii, const Span_141027730<const float>* pBounds, void* pUnused1, void* pUnused2, Id_141027730 nId)
{
    if (!pSamplers || !pSamplers->pLayer || !pSamplers->pUnknown08)
        return false;
    const Descriptor_141027730* pDescriptor = pSamplers->pLayer->pDescriptor;
    if (!pDescriptor)
        return false;
    if (g_0000000141EBB498 != pDescriptor->pClass->nId)
        return false;
    const Shape_141027730* pShape = pDescriptor->pShape;
    if (!pShape)
        return false;
    Resource_141027730* pResource = pDescriptor->pResource;
    void* pTransforms = pResource->GetTransforms();
    const Table_141027730* pTable = pResource->GetTable();
    Index_141027730 nIndex = FindId_141027730(pTable, nId);
    if (nIndex.nValue == g_0000000141D38140.nValue)
        return false;
    Value_141027730* pTo = pOut->pData;
    Value_141027730* const pEnd = pOut->End();
    const Position_141027730* pFrom = pPositions->pData;
    const float* pRadius = pRadii->pData;
    const float* pBound = pBounds->pData;
    while (pTo < pEnd)
    {
        Range_141027730 tRange;
        float fMax = *pRadius > *pBound ? *pRadius : *pBound;
        float fMin = *pRadius < *pBound ? *pRadius : *pBound;
        sub_000000014102A460(&tRange, fMin, fMax);
        sub_000000014102AF00(pShape, pFrom, fMax, &tRange);
        sub_00000001410320A0(nIndex.nValue, pShape, tRange.nField, pTransforms, pTo);
        ++pTo;
        pFrom = Advance_141027730(pFrom, pPositions->nStride);
        pRadius = Advance_141027730(pRadius, pRadii->nStride);
        pBound = Advance_141027730(pBound, pBounds->nStride);
    }
    return true;
}
