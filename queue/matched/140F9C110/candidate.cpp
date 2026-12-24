struct Span_140FA0040;
void sub_0000000140FA0040(Span_140FA0040* pSpan);   // 0x0000000140FA0040
struct OtherSpan_140F9C110;
void sub_0000000140FA0040(OtherSpan_140F9C110* pSpan);   // 0x0000000140FA0040
// iblis: differs the original keeps two separate calls to one address, as two folded instances of a template would; with one name the compiler merges them

struct Index_140F9C110 { int nValue; };
extern int g_0000000141C48F60;   // 0x0000000141C48F60
struct Id_140F9C110 { int nValue; };
struct sub_0000000140E88A70_Value;
extern sub_0000000140E88A70_Value g_0000000141DCC0C4;   // 0x0000000141DCC0C4

struct Vector3_1408C1670
{
    float x, y, z;
};
struct Value_140F9C110
{
    int a[3];

    Value_140F9C110() {}
    explicit Value_140F9C110(int n) { a[0] = n; a[1] = n; a[2] = n; }
};
// A row of values nStride bytes apart.
template <class T> struct Span_140F9C110
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    T* End() const { return (T*)((char*)pData + (nStride ? nStride * nCount : (unsigned int)sizeof(T))); }
};
template <class T> inline T* Advance_140F9C110(T* p, unsigned int nStride) { return (T*)((char*)p + nStride); }

struct Entry_140F9C110
{
    char unk0x00[8];
    Id_140F9C110 nId;                           // 0x08
};
struct Table_140F9C110
{
    Entry_140F9C110* pEntries;                  // 0x00
    unsigned int nCount;                    // 0x08
};
struct PointGrid_140FA6C30;
struct Resource_140F9C110
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual const Table_140F9C110* GetTable();      // 0x18
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void* GetTransforms();          // 0x58
};
struct Class_140F9C110
{
    char unk0x00[8];
    int nId;                                // 0x08
};
struct Descriptor_140F9C110
{
    void* pUnknown00;
    Class_140F9C110* pClass;                    // 0x08
    char unk0x10[0x10];
    const PointGrid_140FA6C30* pShape;              // 0x20
    Resource_140F9C110* pResource;              // 0x28
};
struct Layer_140F9C110
{
    char unk0x00[0x18];
    Descriptor_140F9C110* pDescriptor;          // 0x18
};
struct Samplers_140F9C110
{
    Layer_140F9C110* pLayer;                    // 0x00
    void* pUnknown08;                       // 0x08
    Id_140F9C110* pIds;                         // 0x10
    unsigned int nCount;                    // 0x18
};

// The nearest point of a shape found so far, and the shape it is on.
struct Object_140FAE370
{
    float fDistanceSquared;                 // 0x00
    Value_140F9C110 vA;                     // 0x04
    Value_140F9C110 vB;                     // 0x10
    float fUnknown;                         // 0x1C
    const PointGrid_140FA6C30* pShape;              // 0x20
    void* pTransforms;                      // 0x28
    Index_140F9C110 nIndex;                     // 0x30

    Object_140FAE370(const PointGrid_140FA6C30* p, void* q, Index_140F9C110 n) : vB(0), pShape(p), pTransforms(q), nIndex(n) {}
    void Reset(float f) { fDistanceSquared = f; vA = Value_140F9C110(0); fUnknown = 0; }
};
void sub_0000000140FA8B00(const PointGrid_140FA6C30* pGrid, const Vector3_1408C1670* pPosition, float fRadius, Object_140FAE370* pSink);   // 0x0000000140FA8B00

inline Index_140F9C110 FindId_140F9C110(const Table_140F9C110* pTable, Id_140F9C110 nId)
{
    if (nId.nValue)
    {
        for (unsigned int i = 0; i < pTable->nCount; ++i)
        {
            if (nId.nValue == pTable->pEntries[i].nId.nValue)
                return Index_140F9C110{(int)i};
        }
    }
    return (*(Index_140F9C110*)&g_0000000141C48F60);
}

// Finds the nearest point of the sampler's shape for each position, within that position's radius, and writes its
// first value; clears the output when there is no such shape.
// 0x0000000140F9C110
void sub_0000000140F9C110(Span_140F9C110<Value_140F9C110>* pOut, const Samplers_140F9C110* pSamplers, const Span_140F9C110<const Vector3_1408C1670>* pPositions, const Span_140F9C110<const float>* pRadii, unsigned int nSampler)
{
    if (!pSamplers || !pSamplers->pLayer || !pSamplers->pUnknown08 || nSampler >= pSamplers->nCount)
    {
        sub_0000000140FA0040((OtherSpan_140F9C110*)pOut);
        return;
    }
    const Descriptor_140F9C110* pDescriptor = pSamplers->pLayer->pDescriptor;
    Id_140F9C110 nId = pSamplers->pIds[nSampler];
    if (pDescriptor && (*(int*)&g_0000000141DCC0C4) == pDescriptor->pClass->nId)
    {
        const PointGrid_140FA6C30* pShape = pDescriptor->pShape;
        if (pShape)
        {
            void* pTransforms = pDescriptor->pResource->GetTransforms();
            Index_140F9C110 nIndex = FindId_140F9C110(pDescriptor->pResource->GetTable(), nId);
            if (nIndex.nValue != (*(Index_140F9C110*)&g_0000000141C48F60).nValue)
            {
                Value_140F9C110* pTo = pOut->pData;
                Value_140F9C110* const pEnd = pOut->End();
                const Vector3_1408C1670* pFrom = pPositions->pData;
                const float* pRadius = pRadii->pData;
                Object_140FAE370 tNearest(pShape, pTransforms, nIndex);
                while (pTo < pEnd)
                {
                    tNearest.Reset(*pRadius * *pRadius);
                    sub_0000000140FA8B00(pShape, pFrom, *pRadius, &tNearest);
                    *pTo = tNearest.vA;
                    ++pTo;
                    pFrom = Advance_140F9C110(pFrom, pPositions->nStride);
                    pRadius = Advance_140F9C110(pRadius, pRadii->nStride);
                }
                return;
            }
        }
    }
    sub_0000000140FA0040((Span_140FA0040*)pOut);
}
