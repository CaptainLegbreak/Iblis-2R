struct Index_1410283D0 { int nValue; };
extern Index_1410283D0 g_0000000141D38140;   // 0x0000000141D38140
// iblis: differs the "not found" index is an index object, not a plain int
struct Id_1410283D0 { int nValue; };
extern int g_0000000141EBB498;   // 0x0000000141EBB498
// iblis: differs only the 32-bit id is read here

struct Position_1410283D0
{
    float x, y, z;
};
struct Value_1410283D0
{
    int n0, n1, n2, n3;
};
// A row of values nStride bytes apart.
template <class T> struct Span_1410283D0
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    T* End() const { return (T*)((char*)pData + (nStride ? nStride * nCount : (unsigned int)sizeof(T))); }
};
template <class T> inline T* Advance_1410283D0(T* p, unsigned int nStride) { return (T*)((char*)p + nStride); }

struct Entry_1410283D0
{
    char unk0x00[8];
    Id_1410283D0 nId;                           // 0x08
};
struct Table_1410283D0
{
    Entry_1410283D0* pEntries;                  // 0x00
    unsigned int nCount;                    // 0x08
};
struct Shape_1410283D0;
struct Resource_1410283D0
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual const Table_1410283D0* GetTable();      // 0x18
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void* GetTransforms();          // 0x50
};
struct Class_1410283D0
{
    char unk0x00[8];
    int nId;                                // 0x08
};
struct Descriptor_1410283D0
{
    void* pUnknown00;
    Class_1410283D0* pClass;                    // 0x08
    char unk0x10[0x10];
    const Shape_1410283D0* pShape;              // 0x20
    Resource_1410283D0* pResource;              // 0x28
};
struct Layer_1410283D0
{
    char unk0x00[0x18];
    Descriptor_1410283D0* pDescriptor;          // 0x18
};
struct Samplers_1410283D0
{
    Layer_1410283D0* pLayer;                    // 0x00
    void* pUnknown08;                       // 0x08
    Id_1410283D0* pIds;                         // 0x10
    unsigned int nCount;                    // 0x18
};

struct Range_1410283D0
{
    float fMin;                             // 0x00
    float fMax;                             // 0x04
    float fLimit;                           // 0x08
    int nField;                             // 0x0C
    int nFlag;                              // 0x10

    Range_1410283D0() {}
};

void sub_000000014102A460(Range_1410283D0* pRange, float fMin, float fMax);   // 0x000000014102A460
void sub_000000014102AF00(const Shape_1410283D0* pShape, const Position_1410283D0* pPoint, float fRadius, Range_1410283D0* pRange);   // 0x000000014102AF00
void sub_0000000141031CD0(unsigned int nIndex, const Shape_1410283D0* pShape, int nField, void* pTransforms, Value_1410283D0* pOut);   // 0x0000000141031CD0

inline Index_1410283D0 FindId_1410283D0(const Table_1410283D0* pTable, Id_1410283D0 nId)
{
    if (nId.nValue)
    {
        for (unsigned int i = 0; i < pTable->nCount; ++i)
        {
            if (nId.nValue == pTable->pEntries[i].nId.nValue)
                return Index_1410283D0{(int)i};
        }
    }
    return g_0000000141D38140;
}

// For each out value, clamps the radius to the bound's row, finds the shape point in that range and writes the
// selected field. Returns false when the sampler or its table entry is missing.
// 0x00000001410283D0
bool sub_00000001410283D0(Span_1410283D0<Value_1410283D0>* pOut, const Samplers_1410283D0* pSamplers, const Span_1410283D0<const Position_1410283D0>* pPositions, const Span_1410283D0<const float>* pRadii, const Span_1410283D0<const float>* pBounds, void* pUnused1, void* pUnused2, Id_1410283D0 nId)
{
    if (!pSamplers || !pSamplers->pLayer || !pSamplers->pUnknown08)
        return false;
    const Descriptor_1410283D0* pDescriptor = pSamplers->pLayer->pDescriptor;
    if (!pDescriptor)
        return false;
    if (g_0000000141EBB498 != pDescriptor->pClass->nId)
        return false;
    const Shape_1410283D0* pShape = pDescriptor->pShape;
    if (!pShape)
        return false;
    Resource_1410283D0* pResource = pDescriptor->pResource;
    void* pTransforms = pResource->GetTransforms();
    const Table_1410283D0* pTable = pResource->GetTable();
    Index_1410283D0 nIndex = FindId_1410283D0(pTable, nId);
    if (nIndex.nValue == g_0000000141D38140.nValue)
        return false;
    Value_1410283D0* pTo = pOut->pData;
    Value_1410283D0* const pEnd = pOut->End();
    const Position_1410283D0* pFrom = pPositions->pData;
    const float* pRadius = pRadii->pData;
    const float* pBound = pBounds->pData;
    while (pTo < pEnd)
    {
        Range_1410283D0 tRange;
        float fMax = *pRadius > *pBound ? *pRadius : *pBound;
        float fMin = *pRadius < *pBound ? *pRadius : *pBound;
        sub_000000014102A460(&tRange, fMin, fMax);
        sub_000000014102AF00(pShape, pFrom, fMax, &tRange);
        sub_0000000141031CD0(nIndex.nValue, pShape, tRange.nField, pTransforms, pTo);
        ++pTo;
        pFrom = Advance_1410283D0(pFrom, pPositions->nStride);
        pRadius = Advance_1410283D0(pRadius, pRadii->nStride);
        pBound = Advance_1410283D0(pBound, pBounds->nStride);
    }
    return true;
}
