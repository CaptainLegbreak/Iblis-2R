struct Index_141029D00 { int nValue; };
extern int g_0000000141D38140;   // 0x0000000141D38140
// iblis: differs the "not found" index is an index object, not a plain int
struct Id_141029D00 { int nValue; };
struct sub_0000000140F0CDA0_Value;
extern sub_0000000140F0CDA0_Value g_0000000141EBB498;   // 0x0000000141EBB498
// iblis: differs only the 32-bit id is read here

struct Position_141029D00
{
    float x, y, z;
};
// A row of values nStride bytes apart.
template <class T> struct Span_141029D00
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    T* End() const { return (T*)((char*)pData + (nStride ? nStride * nCount : (unsigned int)sizeof(T))); }
};
template <class T> inline T* Advance_141029D00(T* p, unsigned int nStride) { return (T*)((char*)p + nStride); }

struct Entry_141029D00
{
    char unk0x00[8];
    Id_141029D00 nId;                           // 0x08
};
struct Table_141029D00
{
    Entry_141029D00* pEntries;                  // 0x00
    unsigned int nCount;                    // 0x08
};
struct Shape_141029D00;
struct Resource_141029D00
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual const Table_141029D00* GetTable();      // 0x18
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void* GetTransforms();          // 0x58
};
struct Class_141029D00
{
    char unk0x00[8];
    int nId;                                // 0x08
};
struct Descriptor_141029D00
{
    void* pUnknown00;
    Class_141029D00* pClass;                    // 0x08
    char unk0x10[0x10];
    const Shape_141029D00* pShape;              // 0x20
    Resource_141029D00* pResource;              // 0x28
};
struct Layer_141029D00
{
    char unk0x00[0x18];
    Descriptor_141029D00* pDescriptor;          // 0x18
};
struct Samplers_141029D00
{
    Layer_141029D00* pLayer;                    // 0x00
    void* pUnknown08;                       // 0x08
    Id_141029D00* pIds;                         // 0x10
    unsigned int nCount;                    // 0x18
};

struct Value_141029D00
{
    int x, y, z;

    Value_141029D00();   // 0x00000001403264A0
};
struct Plain_141029D00
{
    int a[3];

    Plain_141029D00() {}
    explicit Plain_141029D00(int n) { a[0] = n; a[1] = n; a[2] = n; }
};

struct Ids_141029D00
{
    char unk0x00[0x18];
    const int* pValues;                     // 0x18
};
struct Weights_141029D00;
struct Other_141029D00;

// The nearest points of a shape found so far, and the shape they are on.
struct Nearest_141029D00
{
    float fRadiusSquared;                   // 0x00
    float fInverseRadius;                   // 0x04
    Plain_141029D00 vA;                     // 0x08
    Plain_141029D00 vB;                     // 0x14
    int nA; int nB;                          // 0x20
    const Shape_141029D00* pShape;
    const Weights_141029D00* pWeights;
    const Other_141029D00* pOther;
    void* pTransforms;
    Index_141029D00 nIndex;
    Value_141029D00* pValues;
    int* pCounts;
    int nFound;
    int nId;

    Nearest_141029D00(const Shape_141029D00* pTheShape, const Weights_141029D00* pTheWeights, const Other_141029D00* pTheOther, void* pTheTransforms, Index_141029D00 nTheIndex, Value_141029D00* pTheValues, int* pTheCounts)
        : fRadiusSquared(0), fInverseRadius(0), vA(0), vB(0), nA(0), nB(0), pShape(pTheShape), pWeights(pTheWeights), pOther(pTheOther), pTransforms(pTheTransforms), nIndex(nTheIndex), pValues(pTheValues), pCounts(pTheCounts), nFound(0), nId(-1) {}
    void Reset(float f, int nTheId) { fRadiusSquared = f * f; fInverseRadius = 1.0f / f; vA = Plain_141029D00(0); nA = 0; nB = 0; nId = nTheId; }
};
void sub_00000001410314C0(const Shape_141029D00* pShape, const Position_141029D00* pPoint, float fRadius, Nearest_141029D00* pNearest);   // 0x00000001410314C0

inline Index_141029D00 FindId_141029D00(const Table_141029D00* pTable, Id_141029D00 nId)
{
    if (nId.nValue)
    {
        for (unsigned int i = 0; i < pTable->nCount; ++i)
        {
            if (nId.nValue == pTable->pEntries[i].nId.nValue)
                return Index_141029D00{(int)i};
        }
    }
    return (*(Index_141029D00*)&g_0000000141D38140);
}

template <class T> struct W_141029D00 { T v; };
// 0x0000000141029D00
bool sub_0000000141029D00(Span_141029D00<Value_141029D00>* pOut, const Samplers_141029D00* pSamplers, const Span_141029D00<const Position_141029D00>* pPositions, const Span_141029D00<const float>* pRadii, const Weights_141029D00* pWeights, Id_141029D00 nId, const Ids_141029D00* pIds, const Other_141029D00* pOther, bool bSecond)
{
    if (!pSamplers || !pSamplers->pLayer || !pSamplers->pUnknown08)
        return false;
    const Descriptor_141029D00* pDescriptor = pSamplers->pLayer->pDescriptor;
    if (!pDescriptor || (*(int*)&g_0000000141EBB498) != pDescriptor->pClass->nId)
        return false;
    const Shape_141029D00* pShape = pDescriptor->pShape;
    if (!pShape)
        return false;
    void* pTransforms = pDescriptor->pResource->GetTransforms();
    Index_141029D00 nIndex = FindId_141029D00(pDescriptor->pResource->GetTable(), nId);
    if (nIndex.nValue == (*(Index_141029D00*)&g_0000000141D38140).nValue)
        return false;
    Value_141029D00 aValues[64];
    int aCounts[64];
    Value_141029D00* pTo = pOut->pData;
    Value_141029D00* const pEnd = pOut->End();
    const Position_141029D00* pFrom = pPositions->pData;
    const float* pRadius = pRadii->pData;
    W_141029D00<const int*> pId = {pIds->pValues};
    Nearest_141029D00 tNearest(pShape, pWeights, pOther, pTransforms, nIndex, aValues, aCounts);
    while (pTo < pEnd)
    {
        tNearest.Reset(*pRadius, *pId.v);
        sub_00000001410314C0(pShape, pFrom, *pRadius, &tNearest);
        *pTo = (Value_141029D00&)(bSecond ? tNearest.vB : tNearest.vA);
        ++pTo;
        pFrom = Advance_141029D00(pFrom, pPositions->nStride);
        pRadius = Advance_141029D00(pRadius, pRadii->nStride);
        ++pId.v;
    }
    return true;
}
