struct StridedArray_141023910;
void sub_0000000141023910(StridedArray_141023910* pSpan);   // 0x0000000141023910
struct OtherSpan_141021800;
void sub_0000000141023910(OtherSpan_141021800* pSpan);   // 0x0000000141023910
// iblis: differs the original keeps two separate calls to one address, as two folded instances of a template would; with one name the compiler merges them

struct Index_141021800 { int nValue; };
extern int g_0000000141D38140;   // 0x0000000141D38140
// iblis: differs the "not found" index is an index object, not a plain int
struct Id_141021800 { int nValue; };
struct sub_0000000140F0CDA0_Value;
extern sub_0000000140F0CDA0_Value g_0000000141EBB498;   // 0x0000000141EBB498
// iblis: differs only the 32-bit id is read here

struct Position_141020C20
{
    float x, y, z;
};
struct Value_141021800
{
    int a[1];

    Value_141021800() {}
    explicit Value_141021800(int n) { a[0] = n; }
};
// A row of values nStride bytes apart.
template <class T> struct Span_141021800
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    T* End() const { return (T*)((char*)pData + (nStride ? nStride * nCount : (unsigned int)sizeof(T))); }
};
template <class T> inline T* Advance_141021800(T* p, unsigned int nStride) { return (T*)((char*)p + nStride); }

struct Entry_141021800
{
    char unk0x00[8];
    Id_141021800 nId;                           // 0x08
};
struct Table_141021800
{
    Entry_141021800* pEntries;                  // 0x00
    unsigned int nCount;                    // 0x08
};
struct Shape_141020C20;
struct Resource_141021800
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual const Table_141021800* GetTable();      // 0x18
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void* GetTransforms();          // 0x58
};
struct Class_141021800
{
    char unk0x00[8];
    int nId;                                // 0x08
};
struct Descriptor_141021800
{
    void* pUnknown00;
    Class_141021800* pClass;                    // 0x08
    char unk0x10[0x10];
    const Shape_141020C20* pShape;              // 0x20
    Resource_141021800* pResource;              // 0x28
};
struct Layer_141021800
{
    char unk0x00[0x18];
    Descriptor_141021800* pDescriptor;          // 0x18
};
struct Samplers_141021800
{
    Layer_141021800* pLayer;                    // 0x00
    void* pUnknown08;                       // 0x08
    Id_141021800* pIds;                         // 0x10
    unsigned int nCount;                    // 0x18
};

// The nearest point of a shape found so far, and the shape it is on.
struct Nearest_141020C20
{
    float fDistanceSquared;                 // 0x00
    Value_141021800 vA;                     // 0x04
    Value_141021800 vB;                     // 0x08
    int nUnknown;                           // 0x0C
    const Shape_141020C20* pShape;              // 0x10
    void* pTransforms;                      // 0x18
    Index_141021800 nIndex;                     // 0x20

    Nearest_141020C20(const Shape_141020C20* p, void* q, Index_141021800 n) : pShape(p), pTransforms(q), nIndex(n) {}
    void Reset(float f) { fDistanceSquared = f; vA = Value_141021800(0x7FFFFFFF); vB = Value_141021800(0x80000000); nUnknown = 0; }
};
void sub_000000014102E920(const Shape_141020C20* pShape, const Position_141020C20* pPoint, float fRadius, Nearest_141020C20* pNearest);   // 0x000000014102E920

inline Index_141021800 FindId_141021800(const Table_141021800* pTable, Id_141021800 nId)
{
    if (nId.nValue)
    {
        for (unsigned int i = 0; i < pTable->nCount; ++i)
        {
            if (nId.nValue == pTable->pEntries[i].nId.nValue)
                return Index_141021800{(int)i};
        }
    }
    return (*(Index_141021800*)&g_0000000141D38140);
}

// Finds the nearest point of the sampler's shape for each position, within that position's radius, and writes its
// second value; clears the output when there is no such shape.
// 0x0000000141021800
void sub_0000000141021800(Span_141021800<Value_141021800>* pOut, const Samplers_141021800* pSamplers, const Span_141021800<const Position_141020C20>* pPositions, const Span_141021800<const float>* pRadii, unsigned int nSampler)
{
    if (!pSamplers || !pSamplers->pLayer || !pSamplers->pUnknown08 || nSampler >= pSamplers->nCount)
    {
        sub_0000000141023910((OtherSpan_141021800*)pOut);
        return;
    }
    const Descriptor_141021800* pDescriptor = pSamplers->pLayer->pDescriptor;
    Id_141021800 nId = pSamplers->pIds[nSampler];
    if (pDescriptor && (*(int*)&g_0000000141EBB498) == pDescriptor->pClass->nId)
    {
        const Shape_141020C20* pShape = pDescriptor->pShape;
        if (pShape)
        {
            void* pTransforms = pDescriptor->pResource->GetTransforms();
            Index_141021800 nIndex = FindId_141021800(pDescriptor->pResource->GetTable(), nId);
            if (nIndex.nValue != (*(Index_141021800*)&g_0000000141D38140).nValue)
            {
                Value_141021800* pTo = pOut->pData;
                Value_141021800* const pEnd = pOut->End();
                const Position_141020C20* pFrom = pPositions->pData;
                const float* pRadius = pRadii->pData;
                Nearest_141020C20 tNearest(pShape, pTransforms, nIndex);
                while (pTo < pEnd)
                {
                    tNearest.Reset(*pRadius * *pRadius);
                    sub_000000014102E920(pShape, pFrom, *pRadius, &tNearest);
                    *pTo = tNearest.vB;
                    ++pTo;
                    pFrom = Advance_141021800(pFrom, pPositions->nStride);
                    pRadius = Advance_141021800(pRadius, pRadii->nStride);
                }
                return;
            }
        }
    }
    sub_0000000141023910((StridedArray_141023910*)pOut);
}
