struct Index_140FA4B10 { int nValue; };
extern int g_0000000141C48F60;   // 0x0000000141C48F60
struct Id_140FA4B10 { int nValue; };
struct sub_0000000140E88A70_Value;
extern sub_0000000140E88A70_Value g_0000000141DCC0C4;   // 0x0000000141DCC0C4

struct Position_140FA47A0
{
    float x, y, z;
};
struct Value_140FA4B10
{
    int a[4];

    Value_140FA4B10() {}
    explicit Value_140FA4B10(int n) { a[0] = n; a[1] = n; a[2] = n; a[3] = n; }
};
// A row of values nStride bytes apart.
template <class T> struct Span_140FA4B10
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    T* End() const { return (T*)((char*)pData + (nStride ? nStride * nCount : (unsigned int)sizeof(T))); }
};
template <class T> inline T* Advance_140FA4B10(T* p, unsigned int nStride) { return (T*)((char*)p + nStride); }

struct Entry_140FA4B10
{
    char unk0x00[8];
    Id_140FA4B10 nId;                           // 0x08
};
struct Table_140FA4B10
{
    Entry_140FA4B10* pEntries;                  // 0x00
    unsigned int nCount;                    // 0x08
};
struct Shape_140FA47A0;
struct Resource_140FA4B10
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual const Table_140FA4B10* GetTable();      // 0x18
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void* GetTransforms();          // 0x58
};
struct Class_140FA4B10
{
    char unk0x00[8];
    int nId;                                // 0x08
};
struct Descriptor_140FA4B10
{
    void* pUnknown00;
    Class_140FA4B10* pClass;                    // 0x08
    char unk0x10[0x10];
    const Shape_140FA47A0* pShape;              // 0x20
    Resource_140FA4B10* pResource;              // 0x28
};
struct Layer_140FA4B10
{
    char unk0x00[0x18];
    Descriptor_140FA4B10* pDescriptor;          // 0x18
};
struct Samplers_140FA4B10
{
    Layer_140FA4B10* pLayer;                    // 0x00
    void* pUnknown08;                       // 0x08
    Id_140FA4B10* pIds;                         // 0x10
    unsigned int nCount;                    // 0x18
};

struct Raw_140FA4B10 { int x, y, z, w; };
struct Returned_140FA4B10 { int a[4]; };
// 0x0000000140FA62C0
static __declspec(noinline) Returned_140FA4B10 sub_0000000140FA62C0()
{
    Returned_140FA4B10 t;
    for (int i = 0; i < 4; ++i)
        t.a[i] = 0x7FFFFFFF;
    return t;
}
// 0x0000000140FA62B0
static __declspec(noinline) Returned_140FA4B10 sub_0000000140FA62B0()
{
    Returned_140FA4B10 t;
    for (int i = 0; i < 4; ++i)
        t.a[i] = (int)0x80000000;
    return t;
}
// The nearest point of a shape found so far, and the shape it is on.
struct Nearest_140FA47A0
{
    float fDistanceSquared;                 // 0x00
    Value_140FA4B10 vA;                     // 0x04
    Value_140FA4B10 vB;                     // 0x14
    int fUnknown;                         // 0x24
    const Shape_140FA47A0* pShape;              // 0x28
    void* pTransforms;                      // 0x30
    Index_140FA4B10 nIndex;                     // 0x38

    Nearest_140FA47A0(const Shape_140FA47A0* p, void* q, Index_140FA4B10 n) : fDistanceSquared(0), vA(0), vB(0), fUnknown(0), pShape(p), pTransforms(q), nIndex(n) {}
    void Reset(float f) { fDistanceSquared = f; (Returned_140FA4B10&)vA = sub_0000000140FA62C0(); (Returned_140FA4B10&)vB = sub_0000000140FA62B0(); fUnknown = 0; }
};
void sub_0000000140FAB3C0(const Shape_140FA47A0* pShape, const Position_140FA47A0* pPoint, float fRadius, Nearest_140FA47A0* pNearest);   // 0x0000000140FAB3C0

inline Index_140FA4B10 FindId_140FA4B10(const Table_140FA4B10* pTable, Id_140FA4B10 nId)
{
    if (nId.nValue)
    {
        for (unsigned int i = 0; i < pTable->nCount; ++i)
        {
            if (nId.nValue == pTable->pEntries[i].nId.nValue)
                return Index_140FA4B10{(int)i};
        }
    }
    return (*(Index_140FA4B10*)&g_0000000141C48F60);
}

// Finds the nearest point of the sampler's shape for each position, within that position's radius, and writes its
// second value; false when there is no such shape.
// 0x0000000140FA4B10
bool sub_0000000140FA4B10(Span_140FA4B10<Value_140FA4B10>* pOut, const Samplers_140FA4B10* pSamplers, const Span_140FA4B10<const Position_140FA47A0>* pPositions, const Span_140FA4B10<const float>* pRadii, Id_140FA4B10 nId)
{
    if (!pSamplers || !pSamplers->pLayer || !pSamplers->pUnknown08)
        return false;
    const Descriptor_140FA4B10* pDescriptor = pSamplers->pLayer->pDescriptor;
    if (!pDescriptor || (*(int*)&g_0000000141DCC0C4) != pDescriptor->pClass->nId)
        return false;
    const Shape_140FA47A0* pShape = pDescriptor->pShape;
    if (!pShape)
        return false;
    void* pTransforms = pDescriptor->pResource->GetTransforms();
    Index_140FA4B10 nIndex = FindId_140FA4B10(pDescriptor->pResource->GetTable(), nId);
    if (nIndex.nValue == (*(Index_140FA4B10*)&g_0000000141C48F60).nValue)
        return false;
    Value_140FA4B10* pTo = pOut->pData;
    Value_140FA4B10* const pEnd = pOut->End();
    const Position_140FA47A0* pFrom = pPositions->pData;
    const float* pRadius = pRadii->pData;
    Nearest_140FA47A0 tNearest(pShape, pTransforms, nIndex);
    while (pTo < pEnd)
    {
        tNearest.Reset(*pRadius * *pRadius);
        sub_0000000140FAB3C0(pShape, pFrom, *pRadius, &tNearest);
        *pTo = tNearest.vB;
        ++pTo;
        pFrom = Advance_140FA4B10(pFrom, pPositions->nStride);
        pRadius = Advance_140FA4B10(pRadius, pRadii->nStride);
    }
    return true;
}
