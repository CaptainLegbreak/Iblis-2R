struct D2Buffer141022C80Strc;
void sub_0000000141022C80(D2Buffer141022C80Strc* pSpan);   // 0x0000000141022C80
struct OtherSpan_141021230;
void sub_0000000141022C80(OtherSpan_141021230* pSpan);   // 0x0000000141022C80
// iblis: differs the original keeps two separate calls to one address, as two folded instances of a template would; with one name the compiler merges them

struct Index_141021230 { int nValue; };
extern int g_0000000141D38140;   // 0x0000000141D38140
// iblis: differs the "not found" index is an index object, not a plain int
struct Id_141021230 { int nValue; };
struct sub_0000000140F0CDA0_Value;
extern sub_0000000140F0CDA0_Value g_0000000141EBB498;   // 0x0000000141EBB498
// iblis: differs only the 32-bit id is read here
extern float g_0000000142068548;   // 0x0000000142068548
extern float g_00000001426219F0;   // 0x00000001426219F0

struct Position_141020650
{
    float x, y, z;
};
struct Value_141021230
{
    float a[2];

    Value_141021230() {}
    explicit Value_141021230(float n) { a[0] = n; a[1] = n; }
};
// A row of values nStride bytes apart.
template <class T> struct Span_141021230
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    T* End() const { return (T*)((char*)pData + (nStride ? nStride * nCount : (unsigned int)sizeof(T))); }
};
template <class T> inline T* Advance_141021230(T* p, unsigned int nStride) { return (T*)((char*)p + nStride); }

struct Entry_141021230
{
    char unk0x00[8];
    Id_141021230 nId;                           // 0x08
};
struct Table_141021230
{
    Entry_141021230* pEntries;                  // 0x00
    unsigned int nCount;                    // 0x08
};
struct Shape_141020650;
struct Resource_141021230
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual const Table_141021230* GetTable();      // 0x18
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void* GetTransforms();          // 0x58
};
struct Class_141021230
{
    char unk0x00[8];
    int nId;                                // 0x08
};
struct Descriptor_141021230
{
    void* pUnknown00;
    Class_141021230* pClass;                    // 0x08
    char unk0x10[0x10];
    const Shape_141020650* pShape;              // 0x20
    Resource_141021230* pResource;              // 0x28
};
struct Layer_141021230
{
    char unk0x00[0x18];
    Descriptor_141021230* pDescriptor;          // 0x18
};
struct Samplers_141021230
{
    Layer_141021230* pLayer;                    // 0x00
    void* pUnknown08;                       // 0x08
    Id_141021230* pIds;                         // 0x10
    unsigned int nCount;                    // 0x18
};

// The nearest point of a shape found so far, and the shape it is on.
struct Nearest_141020650
{
    float fDistanceSquared;                 // 0x00
    Value_141021230 vA;                     // 0x04
    Value_141021230 vB;                     // 0x0C
    int nUnknown;                           // 0x14
    const Shape_141020650* pShape;              // 0x18
    void* pTransforms;                      // 0x20
    Index_141021230 nIndex;                     // 0x28

    Nearest_141020650(const Shape_141020650* p, void* q, Index_141021230 n) : pShape(p), pTransforms(q), nIndex(n) {}
    void Reset(float f) { fDistanceSquared = f; vA = Value_141021230(g_0000000142068548); vB = Value_141021230(g_00000001426219F0); nUnknown = 0; }
};
void sub_000000014102DAD0(const Shape_141020650* pShape, const Position_141020650* pPoint, float fRadius, Nearest_141020650* pNearest);   // 0x000000014102DAD0

inline Index_141021230 FindId_141021230(const Table_141021230* pTable, Id_141021230 nId)
{
    if (nId.nValue)
    {
        for (unsigned int i = 0; i < pTable->nCount; ++i)
        {
            if (nId.nValue == pTable->pEntries[i].nId.nValue)
                return Index_141021230{(int)i};
        }
    }
    return (*(Index_141021230*)&g_0000000141D38140);
}

// Finds the nearest point of the sampler's shape for each position, within that position's radius, and writes its
// second value; clears the output when there is no such shape.
// 0x0000000141021230
void sub_0000000141021230(Span_141021230<Value_141021230>* pOut, const Samplers_141021230* pSamplers, const Span_141021230<const Position_141020650>* pPositions, const Span_141021230<const float>* pRadii, unsigned int nSampler)
{
    if (!pSamplers || !pSamplers->pLayer || !pSamplers->pUnknown08 || nSampler >= pSamplers->nCount)
    {
        sub_0000000141022C80((OtherSpan_141021230*)pOut);
        return;
    }
    const Descriptor_141021230* pDescriptor = pSamplers->pLayer->pDescriptor;
    Id_141021230 nId = pSamplers->pIds[nSampler];
    if (pDescriptor && (*(int*)&g_0000000141EBB498) == pDescriptor->pClass->nId)
    {
        const Shape_141020650* pShape = pDescriptor->pShape;
        if (pShape)
        {
            void* pTransforms = pDescriptor->pResource->GetTransforms();
            Index_141021230 nIndex = FindId_141021230(pDescriptor->pResource->GetTable(), nId);
            if (nIndex.nValue != (*(Index_141021230*)&g_0000000141D38140).nValue)
            {
                Value_141021230* pTo = pOut->pData;
                Value_141021230* const pEnd = pOut->End();
                const Position_141020650* pFrom = pPositions->pData;
                const float* pRadius = pRadii->pData;
                Nearest_141020650 tNearest(pShape, pTransforms, nIndex);
                while (pTo < pEnd)
                {
                    tNearest.Reset(*pRadius * *pRadius);
                    sub_000000014102DAD0(pShape, pFrom, *pRadius, &tNearest);
                    *pTo = tNearest.vB;
                    ++pTo;
                    pFrom = Advance_141021230(pFrom, pPositions->nStride);
                    pRadius = Advance_141021230(pRadius, pRadii->nStride);
                }
                return;
            }
        }
    }
    sub_0000000141022C80((D2Buffer141022C80Strc*)pOut);
}
