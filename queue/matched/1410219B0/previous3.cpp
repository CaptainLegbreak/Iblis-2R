struct Array_141023EB0;
void sub_0000000141023EB0(Array_141023EB0* pSpan);   // 0x0000000141023EB0
struct OtherSpan_1410219B0;
void sub_0000000141023EB0(OtherSpan_1410219B0* pSpan);   // 0x0000000141023EB0
// iblis: differs the original keeps two separate calls to one address, as two folded instances of a template would; with one name the compiler merges them

struct Index_1410219B0 { int nValue; };
extern int g_0000000141D38140;   // 0x0000000141D38140
// iblis: differs the "not found" index is an index object, not a plain int
struct Id_1410219B0 { int nValue; };
struct sub_0000000140F0CDA0_Value;
extern sub_0000000140F0CDA0_Value g_0000000141EBB498;   // 0x0000000141EBB498
// iblis: differs only the 32-bit id is read here

struct Position_141020DD0
{
    float x, y, z;
};
struct Value_1410219B0
{
    int a[2];

    Value_1410219B0() {}
    explicit Value_1410219B0(int n) { a[0] = n; a[1] = n; }
};
// A row of values nStride bytes apart.
template <class T> struct Span_1410219B0
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    T* End() const { return (T*)((char*)pData + (nStride ? nStride * nCount : (unsigned int)sizeof(T))); }
};
template <class T> inline T* Advance_1410219B0(T* p, unsigned int nStride) { return (T*)((char*)p + nStride); }

struct Entry_1410219B0
{
    char unk0x00[8];
    Id_1410219B0 nId;                           // 0x08
};
struct Table_1410219B0
{
    Entry_1410219B0* pEntries;                  // 0x00
    unsigned int nCount;                    // 0x08
};
struct Shape_141020DD0;
struct Resource_1410219B0
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual const Table_1410219B0* GetTable();      // 0x18
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void* GetTransforms();          // 0x58
};
struct Class_1410219B0
{
    char unk0x00[8];
    int nId;                                // 0x08
};
struct Descriptor_1410219B0
{
    void* pUnknown00;
    Class_1410219B0* pClass;                    // 0x08
    char unk0x10[0x10];
    const Shape_141020DD0* pShape;              // 0x20
    Resource_1410219B0* pResource;              // 0x28
};
struct Layer_1410219B0
{
    char unk0x00[0x18];
    Descriptor_1410219B0* pDescriptor;          // 0x18
};
struct Samplers_1410219B0
{
    Layer_1410219B0* pLayer;                    // 0x00
    void* pUnknown08;                       // 0x08
    Id_1410219B0* pIds;                         // 0x10
    unsigned int nCount;                    // 0x18
};

// The nearest point of a shape found so far, and the shape it is on.
struct Nearest_141020DD0
{
    float fDistanceSquared;                 // 0x00
    Value_1410219B0 vA;                     // 0x04
    Value_1410219B0 vB;                     // 0x0C
    int nUnknown;                           // 0x14
    const Shape_141020DD0* pShape;              // 0x18
    void* pTransforms;                      // 0x20
    Index_1410219B0 nIndex;                     // 0x28

    Nearest_141020DD0(const Shape_141020DD0* p, void* q, Index_1410219B0 n) : pShape(p), pTransforms(q), nIndex(n) {}
    void Reset(float f) { fDistanceSquared = f; vA = Value_1410219B0(0x7FFFFFFF); vB = Value_1410219B0(0x80000000); nUnknown = 0; }
};
void sub_000000014102ED20(const Shape_141020DD0* pShape, const Position_141020DD0* pPoint, float fRadius, Nearest_141020DD0* pNearest);   // 0x000000014102ED20

inline Index_1410219B0 FindId_1410219B0(const Table_1410219B0* pTable, Id_1410219B0 nId)
{
    if (nId.nValue)
    {
        for (unsigned int i = 0; i < pTable->nCount; ++i)
        {
            if (nId.nValue == pTable->pEntries[i].nId.nValue)
                return Index_1410219B0{(int)i};
        }
    }
    return (*(Index_1410219B0*)&g_0000000141D38140);
}

// Finds the nearest point of the sampler's shape for each position, within that position's radius, and writes its
// second value; clears the output when there is no such shape.
// 0x00000001410219B0
void sub_00000001410219B0(Span_1410219B0<Value_1410219B0>* pOut, const Samplers_1410219B0* pSamplers, const Span_1410219B0<const Position_141020DD0>* pPositions, const Span_1410219B0<const float>* pRadii, unsigned int nSampler)
{
    if (!pSamplers || !pSamplers->pLayer || !pSamplers->pUnknown08 || nSampler >= pSamplers->nCount)
    {
        sub_0000000141023EB0((OtherSpan_1410219B0*)pOut);
        return;
    }
    const Descriptor_1410219B0* pDescriptor = pSamplers->pLayer->pDescriptor;
    Id_1410219B0 nId = pSamplers->pIds[nSampler];
    if (pDescriptor && (*(int*)&g_0000000141EBB498) == pDescriptor->pClass->nId)
    {
        const Shape_141020DD0* pShape = pDescriptor->pShape;
        if (pShape)
        {
            void* pTransforms = pDescriptor->pResource->GetTransforms();
            Index_1410219B0 nIndex = FindId_1410219B0(pDescriptor->pResource->GetTable(), nId);
            if (nIndex.nValue != (*(Index_1410219B0*)&g_0000000141D38140).nValue)
            {
                Value_1410219B0* pTo = pOut->pData;
                Value_1410219B0* const pEnd = pOut->End();
                const Position_141020DD0* pFrom = pPositions->pData;
                const float* pRadius = pRadii->pData;
                Nearest_141020DD0 tNearest(pShape, pTransforms, nIndex);
                while (pTo < pEnd)
                {
                    tNearest.Reset(*pRadius * *pRadius);
                    sub_000000014102ED20(pShape, pFrom, *pRadius, &tNearest);
                    *pTo = tNearest.vB;
                    ++pTo;
                    pFrom = Advance_1410219B0(pFrom, pPositions->nStride);
                    pRadius = Advance_1410219B0(pRadius, pRadii->nStride);
                }
                return;
            }
        }
    }
    sub_0000000141023EB0((Array_141023EB0*)pOut);
}
