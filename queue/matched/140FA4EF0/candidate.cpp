struct Index_140FA4EF0 { int nValue; };
extern int g_0000000141C48F60;   // 0x0000000141C48F60
struct Id_140FA4EF0 { int nValue; };
struct sub_0000000140E88A70_Value;
extern sub_0000000140E88A70_Value g_0000000141DCC0C4;   // 0x0000000141DCC0C4

struct Vector3_1408C1670
{
    float x, y, z;
};
// A row of values nStride bytes apart.
template <class T> struct Span_140FA4EF0
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    T* End() const { return (T*)((char*)pData + (nStride ? nStride * nCount : (unsigned int)sizeof(T))); }
};
template <class T> inline T* Advance_140FA4EF0(T* p, unsigned int nStride) { return (T*)((char*)p + nStride); }

struct Entry_140FA4EF0
{
    char unk0x00[8];
    Id_140FA4EF0 nId;                           // 0x08
};
struct Table_140FA4EF0
{
    Entry_140FA4EF0* pEntries;                  // 0x00
    unsigned int nCount;                    // 0x08
};
struct PointGrid_140FA6C30;
struct Resource_140FA4EF0
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual const Table_140FA4EF0* GetTable();      // 0x18
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void* GetTransforms();          // 0x58
};
struct Class_140FA4EF0
{
    char unk0x00[8];
    int nId;                                // 0x08
};
struct Descriptor_140FA4EF0
{
    void* pUnknown00;
    Class_140FA4EF0* pClass;                    // 0x08
    char unk0x10[0x10];
    const PointGrid_140FA6C30* pShape;              // 0x20
    Resource_140FA4EF0* pResource;              // 0x28
};
struct Layer_140FA4EF0
{
    char unk0x00[0x18];
    Descriptor_140FA4EF0* pDescriptor;          // 0x18
};
struct Samplers_140FA4EF0
{
    Layer_140FA4EF0* pLayer;                    // 0x00
    void* pUnknown08;                       // 0x08
    Id_140FA4EF0* pIds;                         // 0x10
    unsigned int nCount;                    // 0x18
};

struct Value_140FA4EF0
{
    float x, y;

    Value_140FA4EF0();   // 0x00000001402DCFB0
};
struct Plain_140FA4EF0
{
    float x, y;

    Plain_140FA4EF0() {}
    explicit Plain_140FA4EF0(float n) : x(n), y(n) {}
};

struct Ids_140FA4EF0
{
    char unk0x00[0x18];
    const int* pValues;                     // 0x18
};
struct Weights_140FA4EF0;
struct Other_140FA4EF0;

// The nearest points of a shape found so far, and the shape they are on.
struct Object_140FAE250
{
    float fRadiusSquared;                   // 0x00
    float fInverseRadius;                   // 0x04
    Plain_140FA4EF0 vA;                     // 0x08
    Plain_140FA4EF0 vB;                     // 0x10
    float nA; int nB;                          // 0x18
    const PointGrid_140FA6C30* pShape;
    const Weights_140FA4EF0* pWeights;
    const Other_140FA4EF0* pOther;
    void* pTransforms;
    Index_140FA4EF0 nIndex;
    Value_140FA4EF0* pValues;
    int* pCounts;
    int nFound;
    int nId;

    Object_140FAE250(const PointGrid_140FA6C30* pTheShape, const Weights_140FA4EF0* pTheWeights, const Other_140FA4EF0* pTheOther, void* pTheTransforms, Index_140FA4EF0 nTheIndex, Value_140FA4EF0* pTheValues, int* pTheCounts)
        : fRadiusSquared(0), fInverseRadius(0), vA(0), vB(0), nA(0), nB(0), pShape(pTheShape), pWeights(pTheWeights), pOther(pTheOther), pTransforms(pTheTransforms), nIndex(nTheIndex), pValues(pTheValues), pCounts(pTheCounts), nFound(0), nId(-1) {}
    void Reset(float f, int nTheId) { fRadiusSquared = f * f; fInverseRadius = 1.0f / f; vA = Plain_140FA4EF0(0); nA = 0; nB = 0; nId = nTheId; }
};
void sub_0000000140FABD40(const PointGrid_140FA6C30* pGrid, const Vector3_1408C1670* pPosition, float fRadius, Object_140FAE250* pSink);   // 0x0000000140FABD40

inline Index_140FA4EF0 FindId_140FA4EF0(const Table_140FA4EF0* pTable, Id_140FA4EF0 nId)
{
    if (nId.nValue)
    {
        for (unsigned int i = 0; i < pTable->nCount; ++i)
        {
            if (nId.nValue == pTable->pEntries[i].nId.nValue)
                return Index_140FA4EF0{(int)i};
        }
    }
    return (*(Index_140FA4EF0*)&g_0000000141C48F60);
}

template <class T> struct W_140FA4EF0 { T v; };
// 0x0000000140FA4EF0
bool sub_0000000140FA4EF0(Span_140FA4EF0<Value_140FA4EF0>* pOut, const Samplers_140FA4EF0* pSamplers, const Span_140FA4EF0<const Vector3_1408C1670>* pPositions, const Span_140FA4EF0<const float>* pRadii, const Weights_140FA4EF0* pWeights, Id_140FA4EF0 nId, const Ids_140FA4EF0* pIds, const Other_140FA4EF0* pOther, bool bSecond)
{
    if (!pSamplers || !pSamplers->pLayer || !pSamplers->pUnknown08)
        return false;
    const Descriptor_140FA4EF0* pDescriptor = pSamplers->pLayer->pDescriptor;
    if (!pDescriptor || (*(int*)&g_0000000141DCC0C4) != pDescriptor->pClass->nId)
        return false;
    const PointGrid_140FA6C30* pShape = pDescriptor->pShape;
    if (!pShape)
        return false;
    void* pTransforms = pDescriptor->pResource->GetTransforms();
    Index_140FA4EF0 nIndex = FindId_140FA4EF0(pDescriptor->pResource->GetTable(), nId);
    if (nIndex.nValue == (*(Index_140FA4EF0*)&g_0000000141C48F60).nValue)
        return false;
    Value_140FA4EF0 aValues[64];
    int aCounts[64];
    Value_140FA4EF0* pTo = pOut->pData;
    Value_140FA4EF0* const pEnd = pOut->End();
    const Vector3_1408C1670* pFrom = pPositions->pData;
    const float* pRadius = pRadii->pData;
    W_140FA4EF0<const int*> pId = {pIds->pValues};
    Object_140FAE250 tNearest(pShape, pWeights, pOther, pTransforms, nIndex, aValues, aCounts);
    while (pTo < pEnd)
    {
        tNearest.Reset(*pRadius, *pId.v);
        sub_0000000140FABD40(pShape, pFrom, *pRadius, &tNearest);
        *pTo = (Value_140FA4EF0&)(bSecond ? tNearest.vB : tNearest.vA);
        ++pTo;
        pFrom = Advance_140FA4EF0(pFrom, pPositions->nStride);
        pRadius = Advance_140FA4EF0(pRadius, pRadii->nStride);
        ++pId.v;
    }
    return true;
}
