extern float g_0000000142068548;   // 0x0000000142068548

// 0x000000014102A520
static __declspec(noinline) float* sub_000000014102A520(float* pResult)
{
    *pResult = g_0000000142068548;
    return pResult;
}

extern float g_00000001426219F0;   // 0x00000001426219F0

// 0x000000014102A530
static __declspec(noinline) float* sub_000000014102A530(float* pResult)
{
    *pResult = g_00000001426219F0;
    return pResult;
}

struct Index_1410288D0 { int nValue; };
extern int g_0000000141D38140;   // 0x0000000141D38140
// iblis: differs the "not found" index is an index object, not a plain int
struct Id_1410288D0 { int nValue; };
struct sub_0000000140F0CDA0_Value;
extern sub_0000000140F0CDA0_Value g_0000000141EBB498;   // 0x0000000141EBB498
// iblis: differs only the 32-bit id is read here

struct Position_1410288D0
{
    float x, y, z;
};
struct Value_1410288D0
{
    float a[1];

    Value_1410288D0() {}
    explicit Value_1410288D0(float n) { a[0] = n; }
};
// A row of values nStride bytes apart.
template <class T> struct Span_1410288D0
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    T* End() const { return (T*)((char*)pData + (nStride ? nStride * nCount : (unsigned int)sizeof(T))); }
};
template <class T> inline T* Advance_1410288D0(T* p, unsigned int nStride) { return (T*)((char*)p + nStride); }

struct Entry_1410288D0
{
    char unk0x00[8];
    Id_1410288D0 nId;                           // 0x08
};
struct Table_1410288D0
{
    Entry_1410288D0* pEntries;                  // 0x00
    unsigned int nCount;                    // 0x08
};
struct Shape_1410288D0;
struct Resource_1410288D0
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual const Table_1410288D0* GetTable();      // 0x18
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void* GetTransforms();          // 0x58
};
struct Class_1410288D0
{
    char unk0x00[8];
    int nId;                                // 0x08
};
struct Descriptor_1410288D0
{
    void* pUnknown00;
    Class_1410288D0* pClass;                    // 0x08
    char unk0x10[0x10];
    const Shape_1410288D0* pShape;              // 0x20
    Resource_1410288D0* pResource;              // 0x28
};
struct Layer_1410288D0
{
    char unk0x00[0x18];
    Descriptor_1410288D0* pDescriptor;          // 0x18
};
struct Samplers_1410288D0
{
    Layer_1410288D0* pLayer;                    // 0x00
    void* pUnknown08;                       // 0x08
    Id_1410288D0* pIds;                         // 0x10
    unsigned int nCount;                    // 0x18
};

struct D2UnknownStrc;
D2UnknownStrc* sub_000000014102A3C0(D2UnknownStrc* pNearest, void* pShape, void* pTransforms, int nIndex);   // 0x000000014102A3C0

// The nearest point of a shape found so far, and the shape it is on.
struct Nearest_1410288D0
{
    float fDistanceSquared;                 // 0x00
    Value_1410288D0 vA;                     // 0x04
    Value_1410288D0 vB;                     // 0x08
    float fUnknown;                         // 0x0C
    const Shape_1410288D0* pShape;              // 0x10
    void* pTransforms;                      // 0x18
    Index_1410288D0 nIndex;                     // 0x20

    Nearest_1410288D0(const Shape_1410288D0* p, void* q, Index_1410288D0 n) { sub_000000014102A3C0((D2UnknownStrc*)this, (void*)p, q, n.nValue); }
    void Reset(float f) { fDistanceSquared = f; float t1; vA = *(const Value_1410288D0*)sub_000000014102A520(&t1); float t2; vB = *(const Value_1410288D0*)sub_000000014102A530(&t2); fUnknown = 0; }
};
void sub_000000014102D640(const Shape_1410288D0* pShape, const Position_1410288D0* pPoint, float fRadius, Nearest_1410288D0* pNearest);   // 0x000000014102D640

inline Index_1410288D0 FindId_1410288D0(const Table_1410288D0* pTable, Id_1410288D0 nId)
{
    if (nId.nValue)
    {
        for (unsigned int i = 0; i < pTable->nCount; ++i)
        {
            if (nId.nValue == pTable->pEntries[i].nId.nValue)
                return Index_1410288D0{(int)i};
        }
    }
    return (*(Index_1410288D0*)&g_0000000141D38140);
}

// Finds the nearest point of the sampler's shape for each position, within that position's radius, and writes its
// first value; false when there is no such shape.
// 0x00000001410288D0
bool sub_00000001410288D0(Span_1410288D0<Value_1410288D0>* pOut, const Samplers_1410288D0* pSamplers, const Span_1410288D0<const Position_1410288D0>* pPositions, const Span_1410288D0<const float>* pRadii, Id_1410288D0 nId)
{
    if (!pSamplers || !pSamplers->pLayer || !pSamplers->pUnknown08)
        return false;
    const Descriptor_1410288D0* pDescriptor = pSamplers->pLayer->pDescriptor;
    if (!pDescriptor || (*(int*)&g_0000000141EBB498) != pDescriptor->pClass->nId)
        return false;
    const Shape_1410288D0* pShape = pDescriptor->pShape;
    if (!pShape)
        return false;
    void* pTransforms = pDescriptor->pResource->GetTransforms();
    Index_1410288D0 nIndex = FindId_1410288D0(pDescriptor->pResource->GetTable(), nId);
    if (nIndex.nValue == (*(Index_1410288D0*)&g_0000000141D38140).nValue)
        return false;
    Value_1410288D0* pTo = pOut->pData;
    Value_1410288D0* const pEnd = pOut->End();
    const Position_1410288D0* pFrom = pPositions->pData;
    const float* pRadius = pRadii->pData;
    Nearest_1410288D0 tNearest(pShape, pTransforms, nIndex);
    while (pTo < pEnd)
    {
        tNearest.Reset(*pRadius * *pRadius);
        sub_000000014102D640(pShape, pFrom, *pRadius, &tNearest);
        *pTo = tNearest.vA;
        ++pTo;
        pFrom = Advance_1410288D0(pFrom, pPositions->nStride);
        pRadius = Advance_1410288D0(pRadius, pRadii->nStride);
    }
    return true;
}
