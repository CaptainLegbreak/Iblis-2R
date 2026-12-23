struct Index_141028DE0 { int nValue; };
extern int g_0000000141D38140;   // 0x0000000141D38140
// iblis: differs the "not found" index is an index object, not a plain int
struct Id_141028DE0 { int nValue; };
struct sub_0000000140F0CDA0_Value;
extern sub_0000000140F0CDA0_Value g_0000000141EBB498;   // 0x0000000141EBB498
// iblis: differs only the 32-bit id is read here

struct Position_141028A70
{
    float x, y, z;
};
struct Value_141028DE0
{
    int a[4];

    Value_141028DE0() {}
    explicit Value_141028DE0(int n) { a[0] = n; a[1] = n; a[2] = n; a[3] = n; }
};
// A row of values nStride bytes apart.
template <class T> struct Span_141028DE0
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    T* End() const { return (T*)((char*)pData + (nStride ? nStride * nCount : (unsigned int)sizeof(T))); }
};
template <class T> inline T* Advance_141028DE0(T* p, unsigned int nStride) { return (T*)((char*)p + nStride); }

struct Entry_141028DE0
{
    char unk0x00[8];
    Id_141028DE0 nId;                           // 0x08
};
struct Table_141028DE0
{
    Entry_141028DE0* pEntries;                  // 0x00
    unsigned int nCount;                    // 0x08
};
struct Shape_141028A70;
struct Resource_141028DE0
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual const Table_141028DE0* GetTable();      // 0x18
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void* GetTransforms();          // 0x58
};
struct Class_141028DE0
{
    char unk0x00[8];
    int nId;                                // 0x08
};
struct Descriptor_141028DE0
{
    void* pUnknown00;
    Class_141028DE0* pClass;                    // 0x08
    char unk0x10[0x10];
    const Shape_141028A70* pShape;              // 0x20
    Resource_141028DE0* pResource;              // 0x28
};
struct Layer_141028DE0
{
    char unk0x00[0x18];
    Descriptor_141028DE0* pDescriptor;          // 0x18
};
struct Samplers_141028DE0
{
    Layer_141028DE0* pLayer;                    // 0x00
    void* pUnknown08;                       // 0x08
    Id_141028DE0* pIds;                         // 0x10
    unsigned int nCount;                    // 0x18
};

struct Raw_141028DE0 { int x, y, z, w; };
struct Returned_141028DE0 { int a[4]; };
// 0x000000014102A590
static __declspec(noinline) Returned_141028DE0 sub_000000014102A590()
{
    Returned_141028DE0 t;
    for (int i = 0; i < 4; ++i)
        t.a[i] = 0x7FFFFFFF;
    return t;
}
// 0x000000014102A580
static __declspec(noinline) Returned_141028DE0 sub_000000014102A580()
{
    Returned_141028DE0 t;
    for (int i = 0; i < 4; ++i)
        t.a[i] = (int)0x80000000;
    return t;
}
// The nearest point of a shape found so far, and the shape it is on.
struct Nearest_141028A70
{
    float fDistanceSquared;                 // 0x00
    Value_141028DE0 vA;                     // 0x04
    Value_141028DE0 vB;                     // 0x14
    int fUnknown;                         // 0x24
    const Shape_141028A70* pShape;              // 0x28
    void* pTransforms;                      // 0x30
    Index_141028DE0 nIndex;                     // 0x38

    Nearest_141028A70(const Shape_141028A70* p, void* q, Index_141028DE0 n) : fDistanceSquared(0), vA(0), vB(0), fUnknown(0), pShape(p), pTransforms(q), nIndex(n) {}
    void Reset(float f) { fDistanceSquared = f; (Returned_141028DE0&)vA = sub_000000014102A590(); (Returned_141028DE0&)vB = sub_000000014102A580(); fUnknown = 0; }
};
void sub_000000014102F690(const Shape_141028A70* pShape, const Position_141028A70* pPoint, float fRadius, Nearest_141028A70* pNearest);   // 0x000000014102F690

inline Index_141028DE0 FindId_141028DE0(const Table_141028DE0* pTable, Id_141028DE0 nId)
{
    if (nId.nValue)
    {
        for (unsigned int i = 0; i < pTable->nCount; ++i)
        {
            if (nId.nValue == pTable->pEntries[i].nId.nValue)
                return Index_141028DE0{(int)i};
        }
    }
    return (*(Index_141028DE0*)&g_0000000141D38140);
}

// Finds the nearest point of the sampler's shape for each position, within that position's radius, and writes its
// second value; false when there is no such shape.
// 0x0000000141028DE0
bool sub_0000000141028DE0(Span_141028DE0<Value_141028DE0>* pOut, const Samplers_141028DE0* pSamplers, const Span_141028DE0<const Position_141028A70>* pPositions, const Span_141028DE0<const float>* pRadii, Id_141028DE0 nId)
{
    if (!pSamplers || !pSamplers->pLayer || !pSamplers->pUnknown08)
        return false;
    const Descriptor_141028DE0* pDescriptor = pSamplers->pLayer->pDescriptor;
    if (!pDescriptor || (*(int*)&g_0000000141EBB498) != pDescriptor->pClass->nId)
        return false;
    const Shape_141028A70* pShape = pDescriptor->pShape;
    if (!pShape)
        return false;
    void* pTransforms = pDescriptor->pResource->GetTransforms();
    Index_141028DE0 nIndex = FindId_141028DE0(pDescriptor->pResource->GetTable(), nId);
    if (nIndex.nValue == (*(Index_141028DE0*)&g_0000000141D38140).nValue)
        return false;
    Value_141028DE0* pTo = pOut->pData;
    Value_141028DE0* const pEnd = pOut->End();
    const Position_141028A70* pFrom = pPositions->pData;
    const float* pRadius = pRadii->pData;
    Nearest_141028A70 tNearest(pShape, pTransforms, nIndex);
    while (pTo < pEnd)
    {
        tNearest.Reset(*pRadius * *pRadius);
        sub_000000014102F690(pShape, pFrom, *pRadius, &tNearest);
        *pTo = tNearest.vB;
        ++pTo;
        pFrom = Advance_141028DE0(pFrom, pPositions->nStride);
        pRadius = Advance_141028DE0(pRadius, pRadii->nStride);
    }
    return true;
}
