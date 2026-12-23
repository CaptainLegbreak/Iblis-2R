struct Span_141024310;
void sub_0000000141024310(Span_141024310* pSpan);   // 0x0000000141024310
struct OtherSpan_141021BA0;
void sub_0000000141024310(OtherSpan_141021BA0* pSpan);   // 0x0000000141024310
// iblis: differs the original keeps two separate calls to one address, as two folded instances of a template would; with one name the compiler merges them

struct Index_141021BA0 { int nValue; };
extern int g_0000000141D38140;   // 0x0000000141D38140
// iblis: differs the "not found" index is an index object, not a plain int
struct Id_141021BA0 { int nValue; };
struct sub_0000000140F0CDA0_Value;
extern sub_0000000140F0CDA0_Value g_0000000141EBB498;   // 0x0000000141EBB498
// iblis: differs only the 32-bit id is read here

struct Position_141020FC0
{
    float x, y, z;
};
struct Value_141021BA0
{
    int a[3];

    Value_141021BA0() {}
    explicit Value_141021BA0(int n) { a[0] = n; a[1] = n; a[2] = n; }
};
// A row of values nStride bytes apart.
template <class T> struct Span_141021BA0
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    T* End() const { return (T*)((char*)pData + (nStride ? nStride * nCount : (unsigned int)sizeof(T))); }
};
template <class T> inline T* Advance_141021BA0(T* p, unsigned int nStride) { return (T*)((char*)p + nStride); }

struct Entry_141021BA0
{
    char unk0x00[8];
    Id_141021BA0 nId;                           // 0x08
};
struct Table_141021BA0
{
    Entry_141021BA0* pEntries;                  // 0x00
    unsigned int nCount;                    // 0x08
};
struct Shape_141020FC0;
struct Resource_141021BA0
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual const Table_141021BA0* GetTable();      // 0x18
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void* GetTransforms();          // 0x58
};
struct Class_141021BA0
{
    char unk0x00[8];
    int nId;                                // 0x08
};
struct Descriptor_141021BA0
{
    void* pUnknown00;
    Class_141021BA0* pClass;                    // 0x08
    char unk0x10[0x10];
    const Shape_141020FC0* pShape;              // 0x20
    Resource_141021BA0* pResource;              // 0x28
};
struct Layer_141021BA0
{
    char unk0x00[0x18];
    Descriptor_141021BA0* pDescriptor;          // 0x18
};
struct Samplers_141021BA0
{
    Layer_141021BA0* pLayer;                    // 0x00
    void* pUnknown08;                       // 0x08
    Id_141021BA0* pIds;                         // 0x10
    unsigned int nCount;                    // 0x18
};

// The nearest point of a shape found so far, and the shape it is on.
struct Nearest_141020FC0
{
    float fDistanceSquared;                 // 0x00
    Value_141021BA0 vA;                     // 0x04
    Value_141021BA0 vB;                     // 0x10
    int nUnknown;                           // 0x1C
    const Shape_141020FC0* pShape;              // 0x20
    void* pTransforms;                      // 0x28
    Index_141021BA0 nIndex;                     // 0x30

    Nearest_141020FC0(const Shape_141020FC0* p, void* q, Index_141021BA0 n) : pShape(p), pTransforms(q), nIndex(n) {}
    void Reset(float f) { fDistanceSquared = f; vA = Value_141021BA0(0x7FFFFFFF); vB = Value_141021BA0(0x80000000); nUnknown = 0; }
};
void sub_000000014102F1B0(const Shape_141020FC0* pShape, const Position_141020FC0* pPoint, float fRadius, Nearest_141020FC0* pNearest);   // 0x000000014102F1B0

inline Index_141021BA0 FindId_141021BA0(const Table_141021BA0* pTable, Id_141021BA0 nId)
{
    if (nId.nValue)
    {
        for (unsigned int i = 0; i < pTable->nCount; ++i)
        {
            if (nId.nValue == pTable->pEntries[i].nId.nValue)
                return Index_141021BA0{(int)i};
        }
    }
    return (*(Index_141021BA0*)&g_0000000141D38140);
}

// Finds the nearest point of the sampler's shape for each position, within that position's radius, and writes its
// second value; clears the output when there is no such shape.
// 0x0000000141021BA0
void sub_0000000141021BA0(Span_141021BA0<Value_141021BA0>* pOut, const Samplers_141021BA0* pSamplers, const Span_141021BA0<const Position_141020FC0>* pPositions, const Span_141021BA0<const float>* pRadii, unsigned int nSampler)
{
    if (!pSamplers || !pSamplers->pLayer || !pSamplers->pUnknown08 || nSampler >= pSamplers->nCount)
    {
        sub_0000000141024310((OtherSpan_141021BA0*)pOut);
        return;
    }
    const Descriptor_141021BA0* pDescriptor = pSamplers->pLayer->pDescriptor;
    Id_141021BA0 nId = pSamplers->pIds[nSampler];
    if (pDescriptor && (*(int*)&g_0000000141EBB498) == pDescriptor->pClass->nId)
    {
        const Shape_141020FC0* pShape = pDescriptor->pShape;
        if (pShape)
        {
            void* pTransforms = pDescriptor->pResource->GetTransforms();
            Index_141021BA0 nIndex = FindId_141021BA0(pDescriptor->pResource->GetTable(), nId);
            if (nIndex.nValue != (*(Index_141021BA0*)&g_0000000141D38140).nValue)
            {
                Value_141021BA0* pTo = pOut->pData;
                Value_141021BA0* const pEnd = pOut->End();
                const Position_141020FC0* pFrom = pPositions->pData;
                const float* pRadius = pRadii->pData;
                Nearest_141020FC0 tNearest(pShape, pTransforms, nIndex);
                while (pTo < pEnd)
                {
                    tNearest.Reset(*pRadius * *pRadius);
                    sub_000000014102F1B0(pShape, pFrom, *pRadius, &tNearest);
                    *pTo = tNearest.vB;
                    ++pTo;
                    pFrom = Advance_141021BA0(pFrom, pPositions->nStride);
                    pRadius = Advance_141021BA0(pRadius, pRadii->nStride);
                }
                return;
            }
        }
    }
    sub_0000000141024310((Span_141024310*)pOut);
}
