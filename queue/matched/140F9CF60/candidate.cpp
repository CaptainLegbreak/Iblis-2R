struct D2Buffer140F9E9B0Strc;
void sub_0000000140F9E9B0(D2Buffer140F9E9B0Strc* pSpan);   // 0x0000000140F9E9B0
struct OtherSpan_140F9CF60;
void sub_0000000140F9E9B0(OtherSpan_140F9CF60* pSpan);   // 0x0000000140F9E9B0
// iblis: differs the original keeps two separate calls to one address, as two folded instances of a template would; with one name the compiler merges them

struct Index_140F9CF60 { int nValue; };
extern int g_0000000141C48F60;   // 0x0000000141C48F60
struct Id_140F9CF60 { int nValue; };
struct sub_0000000140E88A70_Value;
extern sub_0000000140E88A70_Value g_0000000141DCC0C4;   // 0x0000000141DCC0C4
extern float g_0000000141F78F58;   // 0x0000000141F78F58
extern float g_0000000142531E90;   // 0x0000000142531E90

struct Vector3_1408C1670
{
    float x, y, z;
};
struct Value_140F9CF60
{
    float a[2];

    Value_140F9CF60() {}
    explicit Value_140F9CF60(float n) { a[0] = n; a[1] = n; }
};
// A row of values nStride bytes apart.
template <class T> struct Span_140F9CF60
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    T* End() const { return (T*)((char*)pData + (nStride ? nStride * nCount : (unsigned int)sizeof(T))); }
};
template <class T> inline T* Advance_140F9CF60(T* p, unsigned int nStride) { return (T*)((char*)p + nStride); }

struct Entry_140F9CF60
{
    char unk0x00[8];
    Id_140F9CF60 nId;                           // 0x08
};
struct Table_140F9CF60
{
    Entry_140F9CF60* pEntries;                  // 0x00
    unsigned int nCount;                    // 0x08
};
struct PointGrid_140FA6C30;
struct Resource_140F9CF60
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual const Table_140F9CF60* GetTable();      // 0x18
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void* GetTransforms();          // 0x58
};
struct Class_140F9CF60
{
    char unk0x00[8];
    int nId;                                // 0x08
};
struct Descriptor_140F9CF60
{
    void* pUnknown00;
    Class_140F9CF60* pClass;                    // 0x08
    char unk0x10[0x10];
    const PointGrid_140FA6C30* pShape;              // 0x20
    Resource_140F9CF60* pResource;              // 0x28
};
struct Layer_140F9CF60
{
    char unk0x00[0x18];
    Descriptor_140F9CF60* pDescriptor;          // 0x18
};
struct Samplers_140F9CF60
{
    Layer_140F9CF60* pLayer;                    // 0x00
    void* pUnknown08;                       // 0x08
    Id_140F9CF60* pIds;                         // 0x10
    unsigned int nCount;                    // 0x18
};

// The nearest point of a shape found so far, and the shape it is on.
struct Bounds_140FA9800
{
    float fDistanceSquared;                 // 0x00
    Value_140F9CF60 vA;                     // 0x04
    Value_140F9CF60 vB;                     // 0x0C
    int nUnknown;                           // 0x14
    const PointGrid_140FA6C30* pShape;              // 0x18
    void* pTransforms;                      // 0x20
    Index_140F9CF60 nIndex;                     // 0x28

    Bounds_140FA9800(const PointGrid_140FA6C30* p, void* q, Index_140F9CF60 n) : pShape(p), pTransforms(q), nIndex(n) {}
    void Reset(float f) { fDistanceSquared = f; vA = Value_140F9CF60(g_0000000141F78F58); vB = Value_140F9CF60(g_0000000142531E90); nUnknown = 0; }
};
void sub_0000000140FA9800(const PointGrid_140FA6C30* pGrid, const Vector3_1408C1670* pPosition, float fRadius, Bounds_140FA9800* pSink);   // 0x0000000140FA9800

inline Index_140F9CF60 FindId_140F9CF60(const Table_140F9CF60* pTable, Id_140F9CF60 nId)
{
    if (nId.nValue)
    {
        for (unsigned int i = 0; i < pTable->nCount; ++i)
        {
            if (nId.nValue == pTable->pEntries[i].nId.nValue)
                return Index_140F9CF60{(int)i};
        }
    }
    return (*(Index_140F9CF60*)&g_0000000141C48F60);
}

// Finds the nearest point of the sampler's shape for each position, within that position's radius, and writes its
// second value; clears the output when there is no such shape.
// 0x0000000140F9CF60
void sub_0000000140F9CF60(Span_140F9CF60<Value_140F9CF60>* pOut, const Samplers_140F9CF60* pSamplers, const Span_140F9CF60<const Vector3_1408C1670>* pPositions, const Span_140F9CF60<const float>* pRadii, unsigned int nSampler)
{
    if (!pSamplers || !pSamplers->pLayer || !pSamplers->pUnknown08 || nSampler >= pSamplers->nCount)
    {
        sub_0000000140F9E9B0((OtherSpan_140F9CF60*)pOut);
        return;
    }
    const Descriptor_140F9CF60* pDescriptor = pSamplers->pLayer->pDescriptor;
    Id_140F9CF60 nId = pSamplers->pIds[nSampler];
    if (pDescriptor && (*(int*)&g_0000000141DCC0C4) == pDescriptor->pClass->nId)
    {
        const PointGrid_140FA6C30* pShape = pDescriptor->pShape;
        if (pShape)
        {
            void* pTransforms = pDescriptor->pResource->GetTransforms();
            Index_140F9CF60 nIndex = FindId_140F9CF60(pDescriptor->pResource->GetTable(), nId);
            if (nIndex.nValue != (*(Index_140F9CF60*)&g_0000000141C48F60).nValue)
            {
                Value_140F9CF60* pTo = pOut->pData;
                Value_140F9CF60* const pEnd = pOut->End();
                const Vector3_1408C1670* pFrom = pPositions->pData;
                const float* pRadius = pRadii->pData;
                Bounds_140FA9800 tNearest(pShape, pTransforms, nIndex);
                while (pTo < pEnd)
                {
                    tNearest.Reset(*pRadius * *pRadius);
                    sub_0000000140FA9800(pShape, pFrom, *pRadius, &tNearest);
                    *pTo = tNearest.vB;
                    ++pTo;
                    pFrom = Advance_140F9CF60(pFrom, pPositions->nStride);
                    pRadius = Advance_140F9CF60(pRadius, pRadii->nStride);
                }
                return;
            }
        }
    }
    sub_0000000140F9E9B0((D2Buffer140F9E9B0Strc*)pOut);
}
