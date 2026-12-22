struct Index_141028FB0 { int nValue; };
extern Index_141028FB0 g_0000000141D38140;   // 0x0000000141D38140
// iblis: differs the "not found" index is an index object, not a plain int
struct Id_141028FB0 { int nValue; };
extern int g_0000000141EBB498;   // 0x0000000141EBB498
// iblis: differs only the 32-bit id is read here

struct Position_141028FB0
{
    float x, y, z;
};
// A row of values nStride bytes apart.
template <class T> struct Span_141028FB0
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    T* End() const { return (T*)((char*)pData + (nStride ? nStride * nCount : (unsigned int)sizeof(T))); }
};
template <class T> inline T* Advance_141028FB0(T* p, unsigned int nStride) { return (T*)((char*)p + nStride); }

struct Entry_141028FB0
{
    char unk0x00[8];
    Id_141028FB0 nId;                           // 0x08
};
struct Table_141028FB0
{
    Entry_141028FB0* pEntries;                  // 0x00
    unsigned int nCount;                    // 0x08
};
struct Shape_141028FB0;
struct Resource_141028FB0
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual const Table_141028FB0* GetTable();      // 0x18
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void* GetTransforms();          // 0x58
};
struct Class_141028FB0
{
    char unk0x00[8];
    int nId;                                // 0x08
};
struct Descriptor_141028FB0
{
    void* pUnknown00;
    Class_141028FB0* pClass;                    // 0x08
    char unk0x10[0x10];
    const Shape_141028FB0* pShape;              // 0x20
    Resource_141028FB0* pResource;              // 0x28
};
struct Layer_141028FB0
{
    char unk0x00[0x18];
    Descriptor_141028FB0* pDescriptor;          // 0x18
};
struct Samplers_141028FB0
{
    Layer_141028FB0* pLayer;                    // 0x00
    void* pUnknown08;                       // 0x08
    Id_141028FB0* pIds;                         // 0x10
    unsigned int nCount;                    // 0x18
};

struct Value_141028FB0
{
    float x;

    Value_141028FB0();   // 0x00000001403264A0
};

struct Ids_141028FB0
{
    char unk0x00[0x18];
    const int* pValues;                     // 0x18
};
struct Weights_141028FB0;
struct Other_141028FB0;

// The nearest points of a shape found so far, and the shape they are on.
struct Nearest_141028FB0
{
    float fRadiusSquared;                   // 0x00
    float fInverseRadius;                   // 0x04
    float aFirst[1];                       // 0x08
    float aSecond[1];                      // 0x0C
    char unk0x10[0x40];
    void* pUnknown;                         // 0x50: aligns the whole

    Nearest_141028FB0(const Shape_141028FB0* pShape, const Weights_141028FB0* pWeights, const Other_141028FB0* pOther, void* pTransforms, Index_141028FB0 nIndex, Value_141028FB0* pValues, int* pCounts);   // 0x000000014101CF10
    void Reset(float fRadius, int nId);   // 0x000000014102A330
};
void sub_000000014102FB40(const Shape_141028FB0* pShape, const Position_141028FB0* pPoint, float fRadius, Nearest_141028FB0* pNearest);   // 0x000000014102FB40

inline Index_141028FB0 FindId_141028FB0(const Table_141028FB0* pTable, Id_141028FB0 nId)
{
    if (nId.nValue)
    {
        for (unsigned int i = 0; i < pTable->nCount; ++i)
        {
            if (nId.nValue == pTable->pEntries[i].nId.nValue)
                return Index_141028FB0{(int)i};
        }
    }
    return g_0000000141D38140;
}

// 0x0000000141028FB0
bool sub_0000000141028FB0(Span_141028FB0<Value_141028FB0>* pOut, const Samplers_141028FB0* pSamplers, const Span_141028FB0<const Position_141028FB0>* pPositions, const Span_141028FB0<const float>* pRadii, const Weights_141028FB0* pWeights, Id_141028FB0 nId, const Ids_141028FB0* pIds, const Other_141028FB0* pOther, bool bSecond)
{
    if (!pSamplers || !pSamplers->pLayer || !pSamplers->pUnknown08)
        return false;
    const Descriptor_141028FB0* pDescriptor = pSamplers->pLayer->pDescriptor;
    if (!pDescriptor || g_0000000141EBB498 != pDescriptor->pClass->nId)
        return false;
    const Shape_141028FB0* pShape = pDescriptor->pShape;
    if (!pShape)
        return false;
    void* pTransforms = pDescriptor->pResource->GetTransforms();
    Index_141028FB0 nIndex = FindId_141028FB0(pDescriptor->pResource->GetTable(), nId);
    if (nIndex.nValue == g_0000000141D38140.nValue)
        return false;
    Value_141028FB0 aValues[64];
    int aCounts[64];
    Value_141028FB0* pTo = pOut->pData;
    Value_141028FB0* const pEnd = pOut->End();
    const float* pRadius = pRadii->pData;
    const Position_141028FB0* pFrom = pPositions->pData;
    const int* pId = [&] { return pIds; }()->pValues;
    Nearest_141028FB0 tNearest(pShape, [&] { return pWeights; }(), [&] { return pOther; }(), pTransforms, nIndex, aValues, aCounts);
    while (pTo < pEnd)
    {
        tNearest.Reset(*pRadius, *pId);
        sub_000000014102FB40(pShape, pFrom, *pRadius, &tNearest);
        *pTo = *(const Value_141028FB0*)(bSecond ? tNearest.aSecond : tNearest.aFirst);
        ++pTo;
        pFrom = Advance_141028FB0(pFrom, pPositions->nStride);
        pRadius = Advance_141028FB0(pRadius, pRadii->nStride);
        ++pId;
    }
    return true;
}
