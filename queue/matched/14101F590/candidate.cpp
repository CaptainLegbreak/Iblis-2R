struct Array_141023EB0;
void sub_0000000141023EB0(Array_141023EB0* pSpan);   // 0x0000000141023EB0
struct OtherSpan_14101F590;
void sub_0000000141023EB0(OtherSpan_14101F590* pSpan);   // 0x0000000141023EB0
// iblis: differs the original keeps two separate calls to one address, as two folded instances of a template would; with one name the compiler merges them

struct Index_14101F590 { int nValue; };
extern int g_0000000141D38140;   // 0x0000000141D38140
// iblis: differs the "not found" index is an index object, not a plain int
struct Id_14101F590 { int nValue; };
struct sub_0000000140F0CDA0_Value;
extern sub_0000000140F0CDA0_Value g_0000000141EBB498;   // 0x0000000141EBB498
// iblis: differs only the 32-bit id is read here

struct Position_14101F590
{
    float x, y, z;
};
struct Value_14101F590
{
    int a[2];

    Value_14101F590() {}
    explicit Value_14101F590(int n) { a[0] = n; a[1] = n; }
};
// A row of values nStride bytes apart.
template <class T> struct Span_14101F590
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    T* End() const { return (T*)((char*)pData + (nStride ? nStride * nCount : (unsigned int)sizeof(T))); }
};
template <class T> inline T* Advance_14101F590(T* p, unsigned int nStride) { return (T*)((char*)p + nStride); }

struct Entry_14101F590
{
    char unk0x00[8];
    Id_14101F590 nId;                           // 0x08
};
struct Table_14101F590
{
    Entry_14101F590* pEntries;                  // 0x00
    unsigned int nCount;                    // 0x08
};
struct Shape_14101F590;
struct Resource_14101F590
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual const Table_14101F590* GetTable();      // 0x18
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void* GetTransforms();          // 0x58
};
struct Class_14101F590
{
    char unk0x00[8];
    int nId;                                // 0x08
};
struct Descriptor_14101F590
{
    void* pUnknown00;
    Class_14101F590* pClass;                    // 0x08
    char unk0x10[0x10];
    const Shape_14101F590* pShape;              // 0x20
    Resource_14101F590* pResource;              // 0x28
};
struct Layer_14101F590
{
    char unk0x00[0x18];
    Descriptor_14101F590* pDescriptor;          // 0x18
};
struct Samplers_14101F590
{
    Layer_14101F590* pLayer;                    // 0x00
    void* pUnknown08;                       // 0x08
    Id_14101F590* pIds;                         // 0x10
    unsigned int nCount;                    // 0x18
};

// The nearest point of a shape found so far, and the shape it is on.
struct Nearest_14101F590
{
    float fDistanceSquared;                 // 0x00
    Value_14101F590 vA;                     // 0x04
    Value_14101F590 vB;                     // 0x0C
    float fUnknown;                         // 0x14
    const Shape_14101F590* pShape;              // 0x18
    void* pTransforms;                      // 0x20
    Index_14101F590 nIndex;                     // 0x28

    Nearest_14101F590(const Shape_14101F590* p, void* q, Index_14101F590 n) : vB(0), pShape(p), pTransforms(q), nIndex(n) {}
    void Reset(float f) { fDistanceSquared = f; vA = Value_14101F590(0); fUnknown = 0; }
};
void sub_000000014102C9C0(const Shape_14101F590* pShape, const Position_14101F590* pPoint, float fRadius, Nearest_14101F590* pNearest);   // 0x000000014102C9C0

inline Index_14101F590 FindId_14101F590(const Table_14101F590* pTable, Id_14101F590 nId)
{
    if (nId.nValue)
    {
        for (unsigned int i = 0; i < pTable->nCount; ++i)
        {
            if (nId.nValue == pTable->pEntries[i].nId.nValue)
                return Index_14101F590{(int)i};
        }
    }
    return (*(Index_14101F590*)&g_0000000141D38140);
}

// Finds the nearest point of the sampler's shape for each position, within that position's radius, and writes its
// second value; clears the output when there is no such shape.
// 0x000000014101F590
void sub_000000014101F590(Span_14101F590<Value_14101F590>* pOut, const Samplers_14101F590* pSamplers, const Span_14101F590<const Position_14101F590>* pPositions, const Span_14101F590<const float>* pRadii, unsigned int nSampler)
{
    if (!pSamplers || !pSamplers->pLayer || !pSamplers->pUnknown08 || nSampler >= pSamplers->nCount)
    {
        sub_0000000141023EB0((OtherSpan_14101F590*)pOut);
        return;
    }
    const Descriptor_14101F590* pDescriptor = pSamplers->pLayer->pDescriptor;
    Id_14101F590 nId = pSamplers->pIds[nSampler];
    if (pDescriptor && (*(int*)&g_0000000141EBB498) == pDescriptor->pClass->nId)
    {
        const Shape_14101F590* pShape = pDescriptor->pShape;
        if (pShape)
        {
            void* pTransforms = pDescriptor->pResource->GetTransforms();
            Index_14101F590 nIndex = FindId_14101F590(pDescriptor->pResource->GetTable(), nId);
            if (nIndex.nValue != (*(Index_14101F590*)&g_0000000141D38140).nValue)
            {
                Value_14101F590* pTo = pOut->pData;
                Value_14101F590* const pEnd = pOut->End();
                const Position_14101F590* pFrom = pPositions->pData;
                const float* pRadius = pRadii->pData;
                Nearest_14101F590 tNearest(pShape, pTransforms, nIndex);
                while (pTo < pEnd)
                {
                    tNearest.Reset(*pRadius * *pRadius);
                    sub_000000014102C9C0(pShape, pFrom, *pRadius, &tNearest);
                    *pTo = tNearest.vB;
                    ++pTo;
                    pFrom = Advance_14101F590(pFrom, pPositions->nStride);
                    pRadius = Advance_14101F590(pRadius, pRadii->nStride);
                }
                return;
            }
        }
    }
    sub_0000000141023EB0((Array_141023EB0*)pOut);
}
