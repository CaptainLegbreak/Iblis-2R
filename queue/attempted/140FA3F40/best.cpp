struct Index_140FA3F40 { int nValue; };
extern Index_140FA3F40 g_0000000141C48F60;   // 0x0000000141C48F60
// iblis: differs the "not found" index is an index object, not a plain int
struct Id_140FA3F40 { int nValue; };
extern int g_0000000141DCC0C4;   // 0x0000000141DCC0C4
// iblis: differs only the 32-bit id is read here

struct Position_140FA3F40
{
    float x, y, z;
};
struct Value_140FA3F40
{
    int n0, n1, n2;
};
// A row of values nStride bytes apart.
template <class T> struct Span_140FA3F40
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    T* End() const { return (T*)((char*)pData + (nStride ? nStride * nCount : (unsigned int)sizeof(T))); }
};
template <class T> inline T* Advance_140FA3F40(T* p, unsigned int nStride) { return (T*)((char*)p + nStride); }

struct Entry_140FA3F40
{
    char unk0x00[8];
    Id_140FA3F40 nId;                           // 0x08
};
struct Table_140FA3F40
{
    Entry_140FA3F40* pEntries;                  // 0x00
    unsigned int nCount;                    // 0x08
};
struct Shape_140FA3F40;
struct Resource_140FA3F40
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual const Table_140FA3F40* GetTable();      // 0x18
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void* GetTransforms();          // 0x50
};
struct Class_140FA3F40
{
    char unk0x00[8];
    int nId;                                // 0x08
};
struct Descriptor_140FA3F40
{
    void* pUnknown00;
    Class_140FA3F40* pClass;                    // 0x08
    char unk0x10[0x10];
    const Shape_140FA3F40* pShape;              // 0x20
    Resource_140FA3F40* pResource;              // 0x28
};
struct Layer_140FA3F40
{
    char unk0x00[0x18];
    Descriptor_140FA3F40* pDescriptor;          // 0x18
};
struct Samplers_140FA3F40
{
    Layer_140FA3F40* pLayer;                    // 0x00
    void* pUnknown08;                       // 0x08
    Id_140FA3F40* pIds;                         // 0x10
    unsigned int nCount;                    // 0x18
};

struct Range_140FA3F40
{
    float fMin;                             // 0x00
    float fMax;                             // 0x04
    float fLimit;                           // 0x08
    int nField;                             // 0x0C
    int nFlag;                              // 0x10

    Range_140FA3F40() {}
};

void sub_0000000140FA6190(Range_140FA3F40* pRange, float fMin, float fMax);   // 0x0000000140FA6190
void sub_0000000140FA6C30(const Shape_140FA3F40* pShape, const Position_140FA3F40* pPoint, float fRadius, Range_140FA3F40* pRange);   // 0x0000000140FA6C30
void sub_0000000140FADAA0(unsigned int nIndex, const Shape_140FA3F40* pShape, int nField, void* pTransforms, Value_140FA3F40* pOut);   // 0x0000000140FADAA0

inline Index_140FA3F40 FindId_140FA3F40(const Table_140FA3F40* pTable, Id_140FA3F40 nId)
{
    if (nId.nValue)
    {
        for (unsigned int i = 0; i < pTable->nCount; ++i)
        {
            if (nId.nValue == pTable->pEntries[i].nId.nValue)
                return Index_140FA3F40{(int)i};
        }
    }
    return g_0000000141C48F60;
}

// For each out value, clamps the radius to the bound's row, finds the shape point in that range and writes the
// selected field. Returns false when the sampler or its table entry is missing.
// 0x0000000140FA3F40
bool sub_0000000140FA3F40(Span_140FA3F40<Value_140FA3F40>* pOut, const Samplers_140FA3F40* pSamplers, const Span_140FA3F40<const Position_140FA3F40>* pPositions, const Span_140FA3F40<const float>* pRadii, const Span_140FA3F40<const float>* pBounds, void* pUnused1, void* pUnused2, Id_140FA3F40 nId)
{
    if (!pSamplers || !pSamplers->pLayer || !pSamplers->pUnknown08)
        return false;
    const Descriptor_140FA3F40* pDescriptor = pSamplers->pLayer->pDescriptor;
    if (!pDescriptor)
        return false;
    if (g_0000000141DCC0C4 != pDescriptor->pClass->nId)
        return false;
    const Shape_140FA3F40* pShape = pDescriptor->pShape;
    if (!pShape)
        return false;
    Resource_140FA3F40* pResource = pDescriptor->pResource;
    void* pTransforms = pResource->GetTransforms();
    const Table_140FA3F40* pTable = pResource->GetTable();
    Index_140FA3F40 nIndex = FindId_140FA3F40(pTable, nId);
    if (nIndex.nValue == g_0000000141C48F60.nValue)
        return false;
    Value_140FA3F40* pTo = pOut->pData;
    Value_140FA3F40* const pEnd = pOut->End();
    const Position_140FA3F40* pFrom = pPositions->pData;
    const float* pRadius = pRadii->pData;
    const float* pBound = pBounds->pData;
    while (pTo < pEnd)
    {
        Range_140FA3F40 tRange;
        float fMax = *pRadius > *pBound ? *pRadius : *pBound;
        float fMin = *pRadius < *pBound ? *pRadius : *pBound;
        sub_0000000140FA6190(&tRange, fMin, fMax);
        sub_0000000140FA6C30(pShape, pFrom, fMax, &tRange);
        sub_0000000140FADAA0(nIndex.nValue, pShape, tRange.nField, pTransforms, pTo);
        ++pTo;
        pFrom = Advance_140FA3F40(pFrom, pPositions->nStride);
        pRadius = Advance_140FA3F40(pRadius, pRadii->nStride);
        pBound = Advance_140FA3F40(pBound, pBounds->nStride);
    }
    return true;
}
