struct Array_141023EB0;
void sub_0000000141023EB0(Array_141023EB0* pSpan);   // 0x0000000141023EB0
struct OtherSpan_141020210;
void sub_0000000141023EB0(OtherSpan_141020210* pSpan);   // 0x0000000141023EB0
// iblis: differs the original keeps two separate calls to one address, as two folded instances of a template would; with one name the compiler merges them

struct Index_141020210 { int nValue; };
extern int g_0000000141D38140;   // 0x0000000141D38140
// iblis: differs the "not found" index is an index object, not a plain int
struct Id_141020210 { int nValue; };
struct sub_0000000140F0CDA0_Value;
extern sub_0000000140F0CDA0_Value g_0000000141EBB498;   // 0x0000000141EBB498
// iblis: differs only the 32-bit id is read here

struct Position_14101F590
{
    float x, y, z;
};
struct Value_141020210
{
    int a[2];

    Value_141020210() {}
    explicit Value_141020210(int n) { a[0] = n; a[1] = n; }
};
// A row of values nStride bytes apart.
template <class T> struct Span_141020210
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    T* End() const { return (T*)((char*)pData + (nStride ? nStride * nCount : (unsigned int)sizeof(T))); }
};
template <class T> inline T* Advance_141020210(T* p, unsigned int nStride) { return (T*)((char*)p + nStride); }

struct Entry_141020210
{
    char unk0x00[8];
    Id_141020210 nId;                           // 0x08
};
struct Table_141020210
{
    Entry_141020210* pEntries;                  // 0x00
    unsigned int nCount;                    // 0x08
};
struct Shape_14101F590;
struct Resource_141020210
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual const Table_141020210* GetTable();      // 0x18
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void* GetTransforms();          // 0x58
};
struct Class_141020210
{
    char unk0x00[8];
    int nId;                                // 0x08
};
struct Descriptor_141020210
{
    void* pUnknown00;
    Class_141020210* pClass;                    // 0x08
    char unk0x10[0x10];
    const Shape_14101F590* pShape;              // 0x20
    Resource_141020210* pResource;              // 0x28
};
struct Layer_141020210
{
    char unk0x00[0x18];
    Descriptor_141020210* pDescriptor;          // 0x18
};
struct Samplers_141020210
{
    Layer_141020210* pLayer;                    // 0x00
    void* pUnknown08;                       // 0x08
    Id_141020210* pIds;                         // 0x10
    unsigned int nCount;                    // 0x18
};

// The nearest point of a shape found so far, and the shape it is on.
struct Nearest_14101F590
{
    float fDistanceSquared;                 // 0x00
    Value_141020210 vA;                     // 0x04
    Value_141020210 vB;                     // 0x0C
    float fUnknown;                         // 0x14
    const Shape_14101F590* pShape;              // 0x18
    void* pTransforms;                      // 0x20
    Index_141020210 nIndex;                     // 0x28

    Nearest_14101F590(const Shape_14101F590* p, void* q, Index_141020210 n) : vB(0), pShape(p), pTransforms(q), nIndex(n) {}
    void Reset(float f) { fDistanceSquared = f; vA = Value_141020210(0); fUnknown = 0; }
};
void sub_000000014102C9C0(const Shape_14101F590* pShape, const Position_14101F590* pPoint, float fRadius, Nearest_14101F590* pNearest);   // 0x000000014102C9C0

inline Index_141020210 FindId_141020210(const Table_141020210* pTable, Id_141020210 nId)
{
    if (nId.nValue)
    {
        for (unsigned int i = 0; i < pTable->nCount; ++i)
        {
            if (nId.nValue == pTable->pEntries[i].nId.nValue)
                return Index_141020210{(int)i};
        }
    }
    return (*(Index_141020210*)&g_0000000141D38140);
}

// Finds the nearest point of the sampler's shape for each position, within that position's radius, and writes its
// first value; clears the output when there is no such shape.
// 0x0000000141020210
void sub_0000000141020210(Span_141020210<Value_141020210>* pOut, const Samplers_141020210* pSamplers, const Span_141020210<const Position_14101F590>* pPositions, const Span_141020210<const float>* pRadii, unsigned int nSampler)
{
    if (!pSamplers || !pSamplers->pLayer || !pSamplers->pUnknown08 || nSampler >= pSamplers->nCount)
    {
        sub_0000000141023EB0((OtherSpan_141020210*)pOut);
        return;
    }
    const Descriptor_141020210* pDescriptor = pSamplers->pLayer->pDescriptor;
    Id_141020210 nId = pSamplers->pIds[nSampler];
    if (pDescriptor && (*(int*)&g_0000000141EBB498) == pDescriptor->pClass->nId)
    {
        const Shape_14101F590* pShape = pDescriptor->pShape;
        if (pShape)
        {
            void* pTransforms = pDescriptor->pResource->GetTransforms();
            Index_141020210 nIndex = FindId_141020210(pDescriptor->pResource->GetTable(), nId);
            if (nIndex.nValue != (*(Index_141020210*)&g_0000000141D38140).nValue)
            {
                Value_141020210* pTo = pOut->pData;
                Value_141020210* const pEnd = pOut->End();
                const Position_14101F590* pFrom = pPositions->pData;
                const float* pRadius = pRadii->pData;
                Nearest_14101F590 tNearest(pShape, pTransforms, nIndex);
                while (pTo < pEnd)
                {
                    tNearest.Reset(*pRadius * *pRadius);
                    sub_000000014102C9C0(pShape, pFrom, *pRadius, &tNearest);
                    *pTo = tNearest.vA;
                    ++pTo;
                    pFrom = Advance_141020210(pFrom, pPositions->nStride);
                    pRadius = Advance_141020210(pRadius, pRadii->nStride);
                }
                return;
            }
        }
    }
    sub_0000000141023EB0((Array_141023EB0*)pOut);
}
