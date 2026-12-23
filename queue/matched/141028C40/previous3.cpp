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

struct Index_141028C40 { int nValue; };
extern int g_0000000141D38140;   // 0x0000000141D38140
// iblis: differs the "not found" index is an index object, not a plain int
struct Id_141028C40 { int nValue; };
struct sub_0000000140F0CDA0_Value;
extern sub_0000000140F0CDA0_Value g_0000000141EBB498;   // 0x0000000141EBB498
// iblis: differs only the 32-bit id is read here

struct Position_1410288D0
{
    float x, y, z;
};
struct Value_141028C40
{
    float a[1];

    Value_141028C40() {}
    explicit Value_141028C40(float n) { a[0] = n; }
};
// A row of values nStride bytes apart.
template <class T> struct Span_141028C40
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    T* End() const { return (T*)((char*)pData + (nStride ? nStride * nCount : (unsigned int)sizeof(T))); }
};
template <class T> inline T* Advance_141028C40(T* p, unsigned int nStride) { return (T*)((char*)p + nStride); }

struct Entry_141028C40
{
    char unk0x00[8];
    Id_141028C40 nId;                           // 0x08
};
struct Table_141028C40
{
    Entry_141028C40* pEntries;                  // 0x00
    unsigned int nCount;                    // 0x08
};
struct Shape_1410288D0;
struct Resource_141028C40
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual const Table_141028C40* GetTable();      // 0x18
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void* GetTransforms();          // 0x58
};
struct Class_141028C40
{
    char unk0x00[8];
    int nId;                                // 0x08
};
struct Descriptor_141028C40
{
    void* pUnknown00;
    Class_141028C40* pClass;                    // 0x08
    char unk0x10[0x10];
    const Shape_1410288D0* pShape;              // 0x20
    Resource_141028C40* pResource;              // 0x28
};
struct Layer_141028C40
{
    char unk0x00[0x18];
    Descriptor_141028C40* pDescriptor;          // 0x18
};
struct Samplers_141028C40
{
    Layer_141028C40* pLayer;                    // 0x00
    void* pUnknown08;                       // 0x08
    Id_141028C40* pIds;                         // 0x10
    unsigned int nCount;                    // 0x18
};

struct D2UnknownStrc;
D2UnknownStrc* sub_000000014102A3C0(D2UnknownStrc* pNearest, void* pShape, void* pTransforms, int nIndex);   // 0x000000014102A3C0

// The nearest point of a shape found so far, and the shape it is on.
struct Nearest_1410288D0
{
    float fDistanceSquared;                 // 0x00
    Value_141028C40 vA;                     // 0x04
    Value_141028C40 vB;                     // 0x08
    float fUnknown;                         // 0x0C
    const Shape_1410288D0* pShape;              // 0x10
    void* pTransforms;                      // 0x18
    Index_141028C40 nIndex;                     // 0x20

    Nearest_1410288D0(const Shape_1410288D0* p, void* q, Index_141028C40 n) { sub_000000014102A3C0((D2UnknownStrc*)this, (void*)p, q, n.nValue); }
    void Reset(float f) { fDistanceSquared = f; float t1; vA = *(const Value_141028C40*)sub_000000014102A520(&t1); float t2; vB = *(const Value_141028C40*)sub_000000014102A530(&t2); fUnknown = 0; }
};
void sub_000000014102D640(const Shape_1410288D0* pShape, const Position_1410288D0* pPoint, float fRadius, Nearest_1410288D0* pNearest);   // 0x000000014102D640

inline Index_141028C40 FindId_141028C40(const Table_141028C40* pTable, Id_141028C40 nId)
{
    if (nId.nValue)
    {
        for (unsigned int i = 0; i < pTable->nCount; ++i)
        {
            if (nId.nValue == pTable->pEntries[i].nId.nValue)
                return Index_141028C40{(int)i};
        }
    }
    return (*(Index_141028C40*)&g_0000000141D38140);
}

// Finds the nearest point of the sampler's shape for each position, within that position's radius, and writes its
// second value; false when there is no such shape.
// 0x0000000141028C40
bool sub_0000000141028C40(Span_141028C40<Value_141028C40>* pOut, const Samplers_141028C40* pSamplers, const Span_141028C40<const Position_1410288D0>* pPositions, const Span_141028C40<const float>* pRadii, Id_141028C40 nId)
{
    if (!pSamplers || !pSamplers->pLayer || !pSamplers->pUnknown08)
        return false;
    const Descriptor_141028C40* pDescriptor = pSamplers->pLayer->pDescriptor;
    if (!pDescriptor || (*(int*)&g_0000000141EBB498) != pDescriptor->pClass->nId)
        return false;
    const Shape_1410288D0* pShape = pDescriptor->pShape;
    if (!pShape)
        return false;
    void* pTransforms = pDescriptor->pResource->GetTransforms();
    Index_141028C40 nIndex = FindId_141028C40(pDescriptor->pResource->GetTable(), nId);
    if (nIndex.nValue == (*(Index_141028C40*)&g_0000000141D38140).nValue)
        return false;
    Value_141028C40* pTo = pOut->pData;
    Value_141028C40* const pEnd = pOut->End();
    const Position_1410288D0* pFrom = pPositions->pData;
    const float* pRadius = pRadii->pData;
    Nearest_1410288D0 tNearest(pShape, pTransforms, nIndex);
    while (pTo < pEnd)
    {
        tNearest.Reset(*pRadius * *pRadius);
        sub_000000014102D640(pShape, pFrom, *pRadius, &tNearest);
        *pTo = tNearest.vB;
        ++pTo;
        pFrom = Advance_141028C40(pFrom, pPositions->nStride);
        pRadius = Advance_141028C40(pRadius, pRadii->nStride);
    }
    return true;
}
