struct Index_141029AB0 { int nValue; };
extern int g_0000000141D38140;   // 0x0000000141D38140
// iblis: differs the "not found" index is an index object, not a plain int
struct Id_141029AB0 { int nValue; };
struct sub_0000000140F0CDA0_Value;
extern sub_0000000140F0CDA0_Value g_0000000141EBB498;   // 0x0000000141EBB498
// iblis: differs only the 32-bit id is read here

struct Position_141029AB0
{
    float x, y, z;
};
// A row of values nStride bytes apart.
template <class T> struct Span_141029AB0
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    T* End() const { return (T*)((char*)pData + (nStride ? nStride * nCount : (unsigned int)sizeof(T))); }
};
template <class T> inline T* Advance_141029AB0(T* p, unsigned int nStride) { return (T*)((char*)p + nStride); }

struct Entry_141029AB0
{
    char unk0x00[8];
    Id_141029AB0 nId;                           // 0x08
};
struct Table_141029AB0
{
    Entry_141029AB0* pEntries;                  // 0x00
    unsigned int nCount;                    // 0x08
};
struct Shape_141029AB0;
struct Resource_141029AB0
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual const Table_141029AB0* GetTable();      // 0x18
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void* GetTransforms();          // 0x58
};
struct Class_141029AB0
{
    char unk0x00[8];
    int nId;                                // 0x08
};
struct Descriptor_141029AB0
{
    void* pUnknown00;
    Class_141029AB0* pClass;                    // 0x08
    char unk0x10[0x10];
    const Shape_141029AB0* pShape;              // 0x20
    Resource_141029AB0* pResource;              // 0x28
};
struct Layer_141029AB0
{
    char unk0x00[0x18];
    Descriptor_141029AB0* pDescriptor;          // 0x18
};
struct Samplers_141029AB0
{
    Layer_141029AB0* pLayer;                    // 0x00
    void* pUnknown08;                       // 0x08
    Id_141029AB0* pIds;                         // 0x10
    unsigned int nCount;                    // 0x18
};

struct Value_141029AB0
{
    int x, y;

    Value_141029AB0();   // 0x00000001403264A0
};
struct Plain_141029AB0
{
    int x, y;

    Plain_141029AB0() {}
    explicit Plain_141029AB0(int n) : x(n), y(n) {}
};

struct Ids_141029AB0
{
    char unk0x00[0x18];
    const int* pValues;                     // 0x18
};
struct Weights_141029AB0;
struct Other_141029AB0;

// The nearest points of a shape found so far, and the shape they are on.
struct Nearest_141029AB0
{
    float fRadiusSquared;                   // 0x00
    float fInverseRadius;                   // 0x04
    Plain_141029AB0 vA;                     // 0x08
    Plain_141029AB0 vB;                     // 0x10
    int nA; int nB;                          // 0x18
    const Shape_141029AB0* pShape;
    const Weights_141029AB0* pWeights;
    const Other_141029AB0* pOther;
    void* pTransforms;
    Index_141029AB0 nIndex;
    Value_141029AB0* pValues;
    int* pCounts;
    int nFound;
    int nId;

    Nearest_141029AB0(const Shape_141029AB0* pTheShape, const Weights_141029AB0* pTheWeights, const Other_141029AB0* pTheOther, void* pTheTransforms, Index_141029AB0 nTheIndex, Value_141029AB0* pTheValues, int* pTheCounts)
        : fRadiusSquared(0), fInverseRadius(0), vA(0), vB(0), nA(0), nB(0), pShape(pTheShape), pWeights(pTheWeights), pOther(pTheOther), pTransforms(pTheTransforms), nIndex(nTheIndex), pValues(pTheValues), pCounts(pTheCounts), nFound(0), nId(-1) {}
    void Reset(float f, int nTheId) { fRadiusSquared = f * f; fInverseRadius = 1.0f / f; vA = Plain_141029AB0(0); nA = 0; nB = 0; nId = nTheId; }
};
void sub_00000001410310C0(const Shape_141029AB0* pShape, const Position_141029AB0* pPoint, float fRadius, Nearest_141029AB0* pNearest);   // 0x00000001410310C0

inline Index_141029AB0 FindId_141029AB0(const Table_141029AB0* pTable, Id_141029AB0 nId)
{
    if (nId.nValue)
    {
        for (unsigned int i = 0; i < pTable->nCount; ++i)
        {
            if (nId.nValue == pTable->pEntries[i].nId.nValue)
                return Index_141029AB0{(int)i};
        }
    }
    return (*(Index_141029AB0*)&g_0000000141D38140);
}

template <class T> struct W_141029AB0 { T v; };
// 0x0000000141029AB0
bool sub_0000000141029AB0(Span_141029AB0<Value_141029AB0>* pOut, const Samplers_141029AB0* pSamplers, const Span_141029AB0<const Position_141029AB0>* pPositions, const Span_141029AB0<const float>* pRadii, const Weights_141029AB0* pWeights, Id_141029AB0 nId, const Ids_141029AB0* pIds, const Other_141029AB0* pOther, bool bSecond)
{
    if (!pSamplers || !pSamplers->pLayer || !pSamplers->pUnknown08)
        return false;
    const Descriptor_141029AB0* pDescriptor = pSamplers->pLayer->pDescriptor;
    if (!pDescriptor || (*(int*)&g_0000000141EBB498) != pDescriptor->pClass->nId)
        return false;
    const Shape_141029AB0* pShape = pDescriptor->pShape;
    if (!pShape)
        return false;
    void* pTransforms = pDescriptor->pResource->GetTransforms();
    Index_141029AB0 nIndex = FindId_141029AB0(pDescriptor->pResource->GetTable(), nId);
    if (nIndex.nValue == (*(Index_141029AB0*)&g_0000000141D38140).nValue)
        return false;
    Value_141029AB0 aValues[64];
    int aCounts[64];
    Value_141029AB0* pTo = pOut->pData;
    Value_141029AB0* const pEnd = pOut->End();
    const Position_141029AB0* pFrom = pPositions->pData;
    const float* pRadius = pRadii->pData;
    W_141029AB0<const int*> pId = {pIds->pValues};
    Nearest_141029AB0 tNearest(pShape, pWeights, pOther, pTransforms, nIndex, aValues, aCounts);
    while (pTo < pEnd)
    {
        tNearest.Reset(*pRadius, *pId.v);
        sub_00000001410310C0(pShape, pFrom, *pRadius, &tNearest);
        *pTo = (Value_141029AB0&)(bSecond ? tNearest.vB : tNearest.vA);
        ++pTo;
        pFrom = Advance_141029AB0(pFrom, pPositions->nStride);
        pRadius = Advance_141029AB0(pRadius, pRadii->nStride);
        ++pId.v;
    }
    return true;
}
