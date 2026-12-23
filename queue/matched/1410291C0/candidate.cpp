struct Index_1410291C0 { int nValue; };
extern int g_0000000141D38140;   // 0x0000000141D38140
// iblis: differs the "not found" index is an index object, not a plain int
struct Id_1410291C0 { int nValue; };
struct sub_0000000140F0CDA0_Value;
extern sub_0000000140F0CDA0_Value g_0000000141EBB498;   // 0x0000000141EBB498
// iblis: differs only the 32-bit id is read here

struct Position_1410291C0
{
    float x, y, z;
};
// A row of values nStride bytes apart.
template <class T> struct Span_1410291C0
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    T* End() const { return (T*)((char*)pData + (nStride ? nStride * nCount : (unsigned int)sizeof(T))); }
};
template <class T> inline T* Advance_1410291C0(T* p, unsigned int nStride) { return (T*)((char*)p + nStride); }

struct Entry_1410291C0
{
    char unk0x00[8];
    Id_1410291C0 nId;                           // 0x08
};
struct Table_1410291C0
{
    Entry_1410291C0* pEntries;                  // 0x00
    unsigned int nCount;                    // 0x08
};
struct Shape_1410291C0;
struct Resource_1410291C0
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual const Table_1410291C0* GetTable();      // 0x18
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void* GetTransforms();          // 0x58
};
struct Class_1410291C0
{
    char unk0x00[8];
    int nId;                                // 0x08
};
struct Descriptor_1410291C0
{
    void* pUnknown00;
    Class_1410291C0* pClass;                    // 0x08
    char unk0x10[0x10];
    const Shape_1410291C0* pShape;              // 0x20
    Resource_1410291C0* pResource;              // 0x28
};
struct Layer_1410291C0
{
    char unk0x00[0x18];
    Descriptor_1410291C0* pDescriptor;          // 0x18
};
struct Samplers_1410291C0
{
    Layer_1410291C0* pLayer;                    // 0x00
    void* pUnknown08;                       // 0x08
    Id_1410291C0* pIds;                         // 0x10
    unsigned int nCount;                    // 0x18
};

struct Value_1410291C0
{
    float x, y;

    Value_1410291C0();   // 0x00000001403264A0
};
struct Plain_1410291C0
{
    float x, y;

    Plain_1410291C0() {}
    explicit Plain_1410291C0(float n) : x(n), y(n) {}
};

struct Ids_1410291C0
{
    char unk0x00[0x18];
    const int* pValues;                     // 0x18
};
struct Weights_1410291C0;
struct Other_1410291C0;

// The nearest points of a shape found so far, and the shape they are on.
struct Nearest_1410291C0
{
    float fRadiusSquared;                   // 0x00
    float fInverseRadius;                   // 0x04
    Plain_1410291C0 vA;                     // 0x08
    Plain_1410291C0 vB;                     // 0x10
    float nA; int nB;                          // 0x18
    const Shape_1410291C0* pShape;
    const Weights_1410291C0* pWeights;
    const Other_1410291C0* pOther;
    void* pTransforms;
    Index_1410291C0 nIndex;
    Value_1410291C0* pValues;
    int* pCounts;
    int nFound;
    int nId;

    Nearest_1410291C0(const Shape_1410291C0* pTheShape, const Weights_1410291C0* pTheWeights, const Other_1410291C0* pTheOther, void* pTheTransforms, Index_1410291C0 nTheIndex, Value_1410291C0* pTheValues, int* pTheCounts)
        : fRadiusSquared(0), fInverseRadius(0), vA(0), vB(0), nA(0), nB(0), pShape(pTheShape), pWeights(pTheWeights), pOther(pTheOther), pTransforms(pTheTransforms), nIndex(nTheIndex), pValues(pTheValues), pCounts(pTheCounts), nFound(0), nId(-1) {}
    void Reset(float f, int nTheId) { fRadiusSquared = f * f; fInverseRadius = 1.0f / f; vA = Plain_1410291C0(0); nA = 0; nB = 0; nId = nTheId; }
};
void sub_0000000141030010(const Shape_1410291C0* pShape, const Position_1410291C0* pPoint, float fRadius, Nearest_1410291C0* pNearest);   // 0x0000000141030010

inline Index_1410291C0 FindId_1410291C0(const Table_1410291C0* pTable, Id_1410291C0 nId)
{
    if (nId.nValue)
    {
        for (unsigned int i = 0; i < pTable->nCount; ++i)
        {
            if (nId.nValue == pTable->pEntries[i].nId.nValue)
                return Index_1410291C0{(int)i};
        }
    }
    return (*(Index_1410291C0*)&g_0000000141D38140);
}

template <class T> struct W_1410291C0 { T v; };
// 0x00000001410291C0
bool sub_00000001410291C0(Span_1410291C0<Value_1410291C0>* pOut, const Samplers_1410291C0* pSamplers, const Span_1410291C0<const Position_1410291C0>* pPositions, const Span_1410291C0<const float>* pRadii, const Weights_1410291C0* pWeights, Id_1410291C0 nId, const Ids_1410291C0* pIds, const Other_1410291C0* pOther, bool bSecond)
{
    if (!pSamplers || !pSamplers->pLayer || !pSamplers->pUnknown08)
        return false;
    const Descriptor_1410291C0* pDescriptor = pSamplers->pLayer->pDescriptor;
    if (!pDescriptor || (*(int*)&g_0000000141EBB498) != pDescriptor->pClass->nId)
        return false;
    const Shape_1410291C0* pShape = pDescriptor->pShape;
    if (!pShape)
        return false;
    void* pTransforms = pDescriptor->pResource->GetTransforms();
    Index_1410291C0 nIndex = FindId_1410291C0(pDescriptor->pResource->GetTable(), nId);
    if (nIndex.nValue == (*(Index_1410291C0*)&g_0000000141D38140).nValue)
        return false;
    Value_1410291C0 aValues[64];
    int aCounts[64];
    Value_1410291C0* pTo = pOut->pData;
    Value_1410291C0* const pEnd = pOut->End();
    const Position_1410291C0* pFrom = pPositions->pData;
    const float* pRadius = pRadii->pData;
    W_1410291C0<const int*> pId = {pIds->pValues};
    Nearest_1410291C0 tNearest(pShape, pWeights, pOther, pTransforms, nIndex, aValues, aCounts);
    while (pTo < pEnd)
    {
        tNearest.Reset(*pRadius, *pId.v);
        sub_0000000141030010(pShape, pFrom, *pRadius, &tNearest);
        *pTo = (Value_1410291C0&)(bSecond ? tNearest.vB : tNearest.vA);
        ++pTo;
        pFrom = Advance_1410291C0(pFrom, pPositions->nStride);
        pRadius = Advance_1410291C0(pRadius, pRadii->nStride);
        ++pId.v;
    }
    return true;
}
