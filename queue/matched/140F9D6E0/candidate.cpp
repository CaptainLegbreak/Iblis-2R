struct Array_140F9FBE0;
void sub_0000000140F9FBE0(Array_140F9FBE0* pSpan);   // 0x0000000140F9FBE0
struct OtherSpan_140F9D6E0;
void sub_0000000140F9FBE0(OtherSpan_140F9D6E0* pSpan);   // 0x0000000140F9FBE0
// iblis: differs the original keeps two separate calls to one address, as two folded instances of a template would; with one name the compiler merges them

struct Index_140F9D6E0 { int nValue; };
extern int g_0000000141C48F60;   // 0x0000000141C48F60
struct Id_140F9D6E0 { int nValue; };
struct sub_0000000140E88A70_Value;
extern sub_0000000140E88A70_Value g_0000000141DCC0C4;   // 0x0000000141DCC0C4

struct Position_140F9CB00
{
    float x, y, z;
};
struct Value_140F9D6E0
{
    int a[2];

    Value_140F9D6E0() {}
    explicit Value_140F9D6E0(int n) { a[0] = n; a[1] = n; }
};
// A row of values nStride bytes apart.
template <class T> struct Span_140F9D6E0
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    T* End() const { return (T*)((char*)pData + (nStride ? nStride * nCount : (unsigned int)sizeof(T))); }
};
template <class T> inline T* Advance_140F9D6E0(T* p, unsigned int nStride) { return (T*)((char*)p + nStride); }

struct Entry_140F9D6E0
{
    char unk0x00[8];
    Id_140F9D6E0 nId;                           // 0x08
};
struct Table_140F9D6E0
{
    Entry_140F9D6E0* pEntries;                  // 0x00
    unsigned int nCount;                    // 0x08
};
struct Shape_140F9CB00;
struct Resource_140F9D6E0
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual const Table_140F9D6E0* GetTable();      // 0x18
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void* GetTransforms();          // 0x58
};
struct Class_140F9D6E0
{
    char unk0x00[8];
    int nId;                                // 0x08
};
struct Descriptor_140F9D6E0
{
    void* pUnknown00;
    Class_140F9D6E0* pClass;                    // 0x08
    char unk0x10[0x10];
    const Shape_140F9CB00* pShape;              // 0x20
    Resource_140F9D6E0* pResource;              // 0x28
};
struct Layer_140F9D6E0
{
    char unk0x00[0x18];
    Descriptor_140F9D6E0* pDescriptor;          // 0x18
};
struct Samplers_140F9D6E0
{
    Layer_140F9D6E0* pLayer;                    // 0x00
    void* pUnknown08;                       // 0x08
    Id_140F9D6E0* pIds;                         // 0x10
    unsigned int nCount;                    // 0x18
};

// The nearest point of a shape found so far, and the shape it is on.
struct Nearest_140F9CB00
{
    float fDistanceSquared;                 // 0x00
    Value_140F9D6E0 vA;                     // 0x04
    Value_140F9D6E0 vB;                     // 0x0C
    int nUnknown;                           // 0x14
    const Shape_140F9CB00* pShape;              // 0x18
    void* pTransforms;                      // 0x20
    Index_140F9D6E0 nIndex;                     // 0x28

    Nearest_140F9CB00(const Shape_140F9CB00* p, void* q, Index_140F9D6E0 n) : pShape(p), pTransforms(q), nIndex(n) {}
    void Reset(float f) { fDistanceSquared = f; vA = Value_140F9D6E0(0x7FFFFFFF); vB = Value_140F9D6E0(0x80000000); nUnknown = 0; }
};
void sub_0000000140FAAA50(const Shape_140F9CB00* pShape, const Position_140F9CB00* pPoint, float fRadius, Nearest_140F9CB00* pNearest);   // 0x0000000140FAAA50

inline Index_140F9D6E0 FindId_140F9D6E0(const Table_140F9D6E0* pTable, Id_140F9D6E0 nId)
{
    if (nId.nValue)
    {
        for (unsigned int i = 0; i < pTable->nCount; ++i)
        {
            if (nId.nValue == pTable->pEntries[i].nId.nValue)
                return Index_140F9D6E0{(int)i};
        }
    }
    return (*(Index_140F9D6E0*)&g_0000000141C48F60);
}

// Finds the nearest point of the sampler's shape for each position, within that position's radius, and writes its
// second value; clears the output when there is no such shape.
// 0x0000000140F9D6E0
void sub_0000000140F9D6E0(Span_140F9D6E0<Value_140F9D6E0>* pOut, const Samplers_140F9D6E0* pSamplers, const Span_140F9D6E0<const Position_140F9CB00>* pPositions, const Span_140F9D6E0<const float>* pRadii, unsigned int nSampler)
{
    if (!pSamplers || !pSamplers->pLayer || !pSamplers->pUnknown08 || nSampler >= pSamplers->nCount)
    {
        sub_0000000140F9FBE0((OtherSpan_140F9D6E0*)pOut);
        return;
    }
    const Descriptor_140F9D6E0* pDescriptor = pSamplers->pLayer->pDescriptor;
    Id_140F9D6E0 nId = pSamplers->pIds[nSampler];
    if (pDescriptor && (*(int*)&g_0000000141DCC0C4) == pDescriptor->pClass->nId)
    {
        const Shape_140F9CB00* pShape = pDescriptor->pShape;
        if (pShape)
        {
            void* pTransforms = pDescriptor->pResource->GetTransforms();
            Index_140F9D6E0 nIndex = FindId_140F9D6E0(pDescriptor->pResource->GetTable(), nId);
            if (nIndex.nValue != (*(Index_140F9D6E0*)&g_0000000141C48F60).nValue)
            {
                Value_140F9D6E0* pTo = pOut->pData;
                Value_140F9D6E0* const pEnd = pOut->End();
                const Position_140F9CB00* pFrom = pPositions->pData;
                const float* pRadius = pRadii->pData;
                Nearest_140F9CB00 tNearest(pShape, pTransforms, nIndex);
                while (pTo < pEnd)
                {
                    tNearest.Reset(*pRadius * *pRadius);
                    sub_0000000140FAAA50(pShape, pFrom, *pRadius, &tNearest);
                    *pTo = tNearest.vB;
                    ++pTo;
                    pFrom = Advance_140F9D6E0(pFrom, pPositions->nStride);
                    pRadius = Advance_140F9D6E0(pRadius, pRadii->nStride);
                }
                return;
            }
        }
    }
    sub_0000000140F9FBE0((Array_140F9FBE0*)pOut);
}
