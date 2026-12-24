struct Index_140FA57E0 { int nValue; };
extern int g_0000000141C48F60;   // 0x0000000141C48F60
struct Id_140FA57E0 { int nValue; };
struct sub_0000000140E88A70_Value;
extern sub_0000000140E88A70_Value g_0000000141DCC0C4;   // 0x0000000141DCC0C4

struct Position_140FA57E0
{
    float x, y, z;
};
// A row of values nStride bytes apart.
template <class T> struct Span_140FA57E0
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    T* End() const { return (T*)((char*)pData + (nStride ? nStride * nCount : (unsigned int)sizeof(T))); }
};
template <class T> inline T* Advance_140FA57E0(T* p, unsigned int nStride) { return (T*)((char*)p + nStride); }

struct Entry_140FA57E0
{
    char unk0x00[8];
    Id_140FA57E0 nId;                           // 0x08
};
struct Table_140FA57E0
{
    Entry_140FA57E0* pEntries;                  // 0x00
    unsigned int nCount;                    // 0x08
};
struct Shape_140FA57E0;
struct Resource_140FA57E0
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual const Table_140FA57E0* GetTable();      // 0x18
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void* GetTransforms();          // 0x58
};
struct Class_140FA57E0
{
    char unk0x00[8];
    int nId;                                // 0x08
};
struct Descriptor_140FA57E0
{
    void* pUnknown00;
    Class_140FA57E0* pClass;                    // 0x08
    char unk0x10[0x10];
    const Shape_140FA57E0* pShape;              // 0x20
    Resource_140FA57E0* pResource;              // 0x28
};
struct Layer_140FA57E0
{
    char unk0x00[0x18];
    Descriptor_140FA57E0* pDescriptor;          // 0x18
};
struct Samplers_140FA57E0
{
    Layer_140FA57E0* pLayer;                    // 0x00
    void* pUnknown08;                       // 0x08
    Id_140FA57E0* pIds;                         // 0x10
    unsigned int nCount;                    // 0x18
};

struct Value_140FA57E0
{
    int x, y;

    Value_140FA57E0();   // 0x00000001402DCFB0
};
struct Plain_140FA57E0
{
    int x, y;

    Plain_140FA57E0() {}
    explicit Plain_140FA57E0(int n) : x(n), y(n) {}
};

struct Ids_140FA57E0
{
    char unk0x00[0x18];
    const int* pValues;                     // 0x18
};
struct Weights_140FA57E0;
struct Other_140FA57E0;

// The nearest points of a shape found so far, and the shape they are on.
struct Nearest_140FA57E0
{
    float fRadiusSquared;                   // 0x00
    float fInverseRadius;                   // 0x04
    Plain_140FA57E0 vA;                     // 0x08
    Plain_140FA57E0 vB;                     // 0x10
    int nA; int nB;                          // 0x18
    const Shape_140FA57E0* pShape;
    const Weights_140FA57E0* pWeights;
    const Other_140FA57E0* pOther;
    void* pTransforms;
    Index_140FA57E0 nIndex;
    Value_140FA57E0* pValues;
    int* pCounts;
    int nFound;
    int nId;

    Nearest_140FA57E0(const Shape_140FA57E0* pTheShape, const Weights_140FA57E0* pTheWeights, const Other_140FA57E0* pTheOther, void* pTheTransforms, Index_140FA57E0 nTheIndex, Value_140FA57E0* pTheValues, int* pTheCounts)
        : fRadiusSquared(0), fInverseRadius(0), vA(0), vB(0), nA(0), nB(0), pShape(pTheShape), pWeights(pTheWeights), pOther(pTheOther), pTransforms(pTheTransforms), nIndex(nTheIndex), pValues(pTheValues), pCounts(pTheCounts), nFound(0), nId(-1) {}
    void Reset(float f, int nTheId) { fRadiusSquared = f * f; fInverseRadius = 1.0f / f; vA = Plain_140FA57E0(0); nA = 0; nB = 0; nId = nTheId; }
};
void sub_0000000140FACDF0(const Shape_140FA57E0* pShape, const Position_140FA57E0* pPoint, float fRadius, Nearest_140FA57E0* pNearest);   // 0x0000000140FACDF0

inline Index_140FA57E0 FindId_140FA57E0(const Table_140FA57E0* pTable, Id_140FA57E0 nId)
{
    if (nId.nValue)
    {
        for (unsigned int i = 0; i < pTable->nCount; ++i)
        {
            if (nId.nValue == pTable->pEntries[i].nId.nValue)
                return Index_140FA57E0{(int)i};
        }
    }
    return (*(Index_140FA57E0*)&g_0000000141C48F60);
}

template <class T> struct W_140FA57E0 { T v; };
// 0x0000000140FA57E0
bool sub_0000000140FA57E0(Span_140FA57E0<Value_140FA57E0>* pOut, const Samplers_140FA57E0* pSamplers, const Span_140FA57E0<const Position_140FA57E0>* pPositions, const Span_140FA57E0<const float>* pRadii, const Weights_140FA57E0* pWeights, Id_140FA57E0 nId, const Ids_140FA57E0* pIds, const Other_140FA57E0* pOther, bool bSecond)
{
    if (!pSamplers || !pSamplers->pLayer || !pSamplers->pUnknown08)
        return false;
    const Descriptor_140FA57E0* pDescriptor = pSamplers->pLayer->pDescriptor;
    if (!pDescriptor || (*(int*)&g_0000000141DCC0C4) != pDescriptor->pClass->nId)
        return false;
    const Shape_140FA57E0* pShape = pDescriptor->pShape;
    if (!pShape)
        return false;
    void* pTransforms = pDescriptor->pResource->GetTransforms();
    Index_140FA57E0 nIndex = FindId_140FA57E0(pDescriptor->pResource->GetTable(), nId);
    if (nIndex.nValue == (*(Index_140FA57E0*)&g_0000000141C48F60).nValue)
        return false;
    Value_140FA57E0 aValues[64];
    int aCounts[64];
    Value_140FA57E0* pTo = pOut->pData;
    Value_140FA57E0* const pEnd = pOut->End();
    const Position_140FA57E0* pFrom = pPositions->pData;
    const float* pRadius = pRadii->pData;
    W_140FA57E0<const int*> pId = {pIds->pValues};
    Nearest_140FA57E0 tNearest(pShape, pWeights, pOther, pTransforms, nIndex, aValues, aCounts);
    while (pTo < pEnd)
    {
        tNearest.Reset(*pRadius, *pId.v);
        sub_0000000140FACDF0(pShape, pFrom, *pRadius, &tNearest);
        *pTo = (Value_140FA57E0&)(bSecond ? tNearest.vB : tNearest.vA);
        ++pTo;
        pFrom = Advance_140FA57E0(pFrom, pPositions->nStride);
        pRadius = Advance_140FA57E0(pRadius, pRadii->nStride);
        ++pId.v;
    }
    return true;
}
