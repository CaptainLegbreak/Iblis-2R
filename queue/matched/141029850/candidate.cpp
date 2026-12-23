struct Index_141029850 { int nValue; };
extern int g_0000000141D38140;   // 0x0000000141D38140
// iblis: differs the "not found" index is an index object, not a plain int
struct Id_141029850 { int nValue; };
struct sub_0000000140F0CDA0_Value;
extern sub_0000000140F0CDA0_Value g_0000000141EBB498;   // 0x0000000141EBB498
// iblis: differs only the 32-bit id is read here

struct Position_141029850
{
    float x, y, z;
};
// A row of values nStride bytes apart.
template <class T> struct Span_141029850
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    T* End() const { return (T*)((char*)pData + (nStride ? nStride * nCount : (unsigned int)sizeof(T))); }
};
template <class T> inline T* Advance_141029850(T* p, unsigned int nStride) { return (T*)((char*)p + nStride); }

struct Entry_141029850
{
    char unk0x00[8];
    Id_141029850 nId;                           // 0x08
};
struct Table_141029850
{
    Entry_141029850* pEntries;                  // 0x00
    unsigned int nCount;                    // 0x08
};
struct Shape_141029850;
struct Resource_141029850
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual const Table_141029850* GetTable();      // 0x18
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void* GetTransforms();          // 0x58
};
struct Class_141029850
{
    char unk0x00[8];
    int nId;                                // 0x08
};
struct Descriptor_141029850
{
    void* pUnknown00;
    Class_141029850* pClass;                    // 0x08
    char unk0x10[0x10];
    const Shape_141029850* pShape;              // 0x20
    Resource_141029850* pResource;              // 0x28
};
struct Layer_141029850
{
    char unk0x00[0x18];
    Descriptor_141029850* pDescriptor;          // 0x18
};
struct Samplers_141029850
{
    Layer_141029850* pLayer;                    // 0x00
    void* pUnknown08;                       // 0x08
    Id_141029850* pIds;                         // 0x10
    unsigned int nCount;                    // 0x18
};

struct Value_141029850
{
    int x;

    Value_141029850();   // 0x00000001403264A0
};
struct Plain_141029850
{
    int x;

    Plain_141029850() {}
    explicit Plain_141029850(int n) : x(n) {}
};

struct Ids_141029850
{
    char unk0x00[0x18];
    const int* pValues;                     // 0x18
};
struct Weights_141029850;
struct Other_141029850;

// The nearest points of a shape found so far, and the shape they are on.
struct Nearest_141029850
{
    float fRadiusSquared;                   // 0x00
    float fInverseRadius;                   // 0x04
    Plain_141029850 vA;                     // 0x08
    Plain_141029850 vB;                     // 0x0C
    int nA; int nB;                          // 0x10
    const Shape_141029850* pShape;
    const Weights_141029850* pWeights;
    const Other_141029850* pOther;
    void* pTransforms;
    Index_141029850 nIndex;
    Value_141029850* pValues;
    int* pCounts;
    int nFound;
    int nId;

    Nearest_141029850(const Shape_141029850* pTheShape, const Weights_141029850* pTheWeights, const Other_141029850* pTheOther, void* pTheTransforms, Index_141029850 nTheIndex, Value_141029850* pTheValues, int* pTheCounts)
        : fRadiusSquared(0), fInverseRadius(0), vA(0), vB(0), nA(0), nB(0), pShape(pTheShape), pWeights(pTheWeights), pOther(pTheOther), pTransforms(pTheTransforms), nIndex(nTheIndex), pValues(pTheValues), pCounts(pTheCounts), nFound(0), nId(-1) {}
    void Reset(float f, int nTheId) { fRadiusSquared = f * f; fInverseRadius = 1.0f / f; vA = Plain_141029850(0); nA = 0; nB = 0; nId = nTheId; }
};
void sub_0000000141030C30(const Shape_141029850* pShape, const Position_141029850* pPoint, float fRadius, Nearest_141029850* pNearest);   // 0x0000000141030C30

inline Index_141029850 FindId_141029850(const Table_141029850* pTable, Id_141029850 nId)
{
    if (nId.nValue)
    {
        for (unsigned int i = 0; i < pTable->nCount; ++i)
        {
            if (nId.nValue == pTable->pEntries[i].nId.nValue)
                return Index_141029850{(int)i};
        }
    }
    return (*(Index_141029850*)&g_0000000141D38140);
}

template <class T> struct W_141029850 { T v; };
// 0x0000000141029850
bool sub_0000000141029850(Span_141029850<Value_141029850>* pOut, const Samplers_141029850* pSamplers, const Span_141029850<const Position_141029850>* pPositions, const Span_141029850<const float>* pRadii, const Weights_141029850* pWeights, Id_141029850 nId, const Ids_141029850* pIds, const Other_141029850* pOther, bool bSecond)
{
    if (!pSamplers || !pSamplers->pLayer || !pSamplers->pUnknown08)
        return false;
    const Descriptor_141029850* pDescriptor = pSamplers->pLayer->pDescriptor;
    if (!pDescriptor || (*(int*)&g_0000000141EBB498) != pDescriptor->pClass->nId)
        return false;
    const Shape_141029850* pShape = pDescriptor->pShape;
    if (!pShape)
        return false;
    void* pTransforms = pDescriptor->pResource->GetTransforms();
    Index_141029850 nIndex = FindId_141029850(pDescriptor->pResource->GetTable(), nId);
    if (nIndex.nValue == (*(Index_141029850*)&g_0000000141D38140).nValue)
        return false;
    Value_141029850 aValues[64];
    int aCounts[64];
    Value_141029850* pTo = pOut->pData;
    Value_141029850* const pEnd = pOut->End();
    const Position_141029850* pFrom = pPositions->pData;
    const float* pRadius = pRadii->pData;
    W_141029850<const int*> pId = {pIds->pValues};
    Nearest_141029850 tNearest(pShape, pWeights, pOther, pTransforms, nIndex, aValues, aCounts);
    while (pTo < pEnd)
    {
        tNearest.Reset(*pRadius, *pId.v);
        sub_0000000141030C30(pShape, pFrom, *pRadius, &tNearest);
        *pTo = (Value_141029850&)(bSecond ? tNearest.vB : tNearest.vA);
        ++pTo;
        pFrom = Advance_141029850(pFrom, pPositions->nStride);
        pRadius = Advance_141029850(pRadius, pRadii->nStride);
        ++pId.v;
    }
    return true;
}
