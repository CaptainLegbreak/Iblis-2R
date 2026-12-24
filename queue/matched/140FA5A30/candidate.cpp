struct Index_140FA5A30 { int nValue; };
extern int g_0000000141C48F60;   // 0x0000000141C48F60
struct Id_140FA5A30 { int nValue; };
struct sub_0000000140E88A70_Value;
extern sub_0000000140E88A70_Value g_0000000141DCC0C4;   // 0x0000000141DCC0C4

struct Vector3_1408C1670
{
    float x, y, z;
};
// A row of values nStride bytes apart.
template <class T> struct Span_140FA5A30
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    T* End() const { return (T*)((char*)pData + (nStride ? nStride * nCount : (unsigned int)sizeof(T))); }
};
template <class T> inline T* Advance_140FA5A30(T* p, unsigned int nStride) { return (T*)((char*)p + nStride); }

struct Entry_140FA5A30
{
    char unk0x00[8];
    Id_140FA5A30 nId;                           // 0x08
};
struct Table_140FA5A30
{
    Entry_140FA5A30* pEntries;                  // 0x00
    unsigned int nCount;                    // 0x08
};
struct PointGrid_140FA6C30;
struct Resource_140FA5A30
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual const Table_140FA5A30* GetTable();      // 0x18
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void* GetTransforms();          // 0x58
};
struct Class_140FA5A30
{
    char unk0x00[8];
    int nId;                                // 0x08
};
struct Descriptor_140FA5A30
{
    void* pUnknown00;
    Class_140FA5A30* pClass;                    // 0x08
    char unk0x10[0x10];
    const PointGrid_140FA6C30* pShape;              // 0x20
    Resource_140FA5A30* pResource;              // 0x28
};
struct Layer_140FA5A30
{
    char unk0x00[0x18];
    Descriptor_140FA5A30* pDescriptor;          // 0x18
};
struct Samplers_140FA5A30
{
    Layer_140FA5A30* pLayer;                    // 0x00
    void* pUnknown08;                       // 0x08
    Id_140FA5A30* pIds;                         // 0x10
    unsigned int nCount;                    // 0x18
};

struct Value_140FA5A30
{
    int x, y, z;

    Value_140FA5A30();   // 0x00000001402DCFB0
};
struct Plain_140FA5A30
{
    int a[3];

    Plain_140FA5A30() {}
    explicit Plain_140FA5A30(int n) { a[0] = n; a[1] = n; a[2] = n; }
};

struct Ids_140FA5A30
{
    char unk0x00[0x18];
    const int* pValues;                     // 0x18
};
struct Weights_140FA5A30;
struct Other_140FA5A30;

// The nearest points of a shape found so far, and the shape they are on.
struct Object_140FADF40
{
    float fRadiusSquared;                   // 0x00
    float fInverseRadius;                   // 0x04
    Plain_140FA5A30 vA;                     // 0x08
    Plain_140FA5A30 vB;                     // 0x14
    int nA; int nB;                          // 0x20
    const PointGrid_140FA6C30* pShape;
    const Weights_140FA5A30* pWeights;
    const Other_140FA5A30* pOther;
    void* pTransforms;
    Index_140FA5A30 nIndex;
    Value_140FA5A30* pValues;
    int* pCounts;
    int nFound;
    int nId;

    Object_140FADF40(const PointGrid_140FA6C30* pTheShape, const Weights_140FA5A30* pTheWeights, const Other_140FA5A30* pTheOther, void* pTheTransforms, Index_140FA5A30 nTheIndex, Value_140FA5A30* pTheValues, int* pTheCounts)
        : fRadiusSquared(0), fInverseRadius(0), vA(0), vB(0), nA(0), nB(0), pShape(pTheShape), pWeights(pTheWeights), pOther(pTheOther), pTransforms(pTheTransforms), nIndex(nTheIndex), pValues(pTheValues), pCounts(pTheCounts), nFound(0), nId(-1) {}
    void Reset(float f, int nTheId) { fRadiusSquared = f * f; fInverseRadius = 1.0f / f; vA = Plain_140FA5A30(0); nA = 0; nB = 0; nId = nTheId; }
};
void sub_0000000140FAD1F0(const PointGrid_140FA6C30* pGrid, const Vector3_1408C1670* pPosition, float fRadius, Object_140FADF40* pSink);   // 0x0000000140FAD1F0

inline Index_140FA5A30 FindId_140FA5A30(const Table_140FA5A30* pTable, Id_140FA5A30 nId)
{
    if (nId.nValue)
    {
        for (unsigned int i = 0; i < pTable->nCount; ++i)
        {
            if (nId.nValue == pTable->pEntries[i].nId.nValue)
                return Index_140FA5A30{(int)i};
        }
    }
    return (*(Index_140FA5A30*)&g_0000000141C48F60);
}

template <class T> struct W_140FA5A30 { T v; };
// 0x0000000140FA5A30
bool sub_0000000140FA5A30(Span_140FA5A30<Value_140FA5A30>* pOut, const Samplers_140FA5A30* pSamplers, const Span_140FA5A30<const Vector3_1408C1670>* pPositions, const Span_140FA5A30<const float>* pRadii, const Weights_140FA5A30* pWeights, Id_140FA5A30 nId, const Ids_140FA5A30* pIds, const Other_140FA5A30* pOther, bool bSecond)
{
    if (!pSamplers || !pSamplers->pLayer || !pSamplers->pUnknown08)
        return false;
    const Descriptor_140FA5A30* pDescriptor = pSamplers->pLayer->pDescriptor;
    if (!pDescriptor || (*(int*)&g_0000000141DCC0C4) != pDescriptor->pClass->nId)
        return false;
    const PointGrid_140FA6C30* pShape = pDescriptor->pShape;
    if (!pShape)
        return false;
    void* pTransforms = pDescriptor->pResource->GetTransforms();
    Index_140FA5A30 nIndex = FindId_140FA5A30(pDescriptor->pResource->GetTable(), nId);
    if (nIndex.nValue == (*(Index_140FA5A30*)&g_0000000141C48F60).nValue)
        return false;
    Value_140FA5A30 aValues[64];
    int aCounts[64];
    Value_140FA5A30* pTo = pOut->pData;
    Value_140FA5A30* const pEnd = pOut->End();
    const Vector3_1408C1670* pFrom = pPositions->pData;
    const float* pRadius = pRadii->pData;
    W_140FA5A30<const int*> pId = {pIds->pValues};
    Object_140FADF40 tNearest(pShape, pWeights, pOther, pTransforms, nIndex, aValues, aCounts);
    while (pTo < pEnd)
    {
        tNearest.Reset(*pRadius, *pId.v);
        sub_0000000140FAD1F0(pShape, pFrom, *pRadius, &tNearest);
        *pTo = (Value_140FA5A30&)(bSecond ? tNearest.vB : tNearest.vA);
        ++pTo;
        pFrom = Advance_140FA5A30(pFrom, pPositions->nStride);
        pRadius = Advance_140FA5A30(pRadius, pRadii->nStride);
        ++pId.v;
    }
    return true;
}
