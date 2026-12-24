struct Buf;
void sub_0000000140F9E580(Buf* pSpan);   // 0x0000000140F9E580
struct OtherSpan_140F9AA20;
void sub_0000000140F9E580(OtherSpan_140F9AA20* pSpan);   // 0x0000000140F9E580
// iblis: differs the original keeps two separate calls to one address, as two folded instances of a template would; with one name the compiler merges them

struct Index_140F9AA20 { int nValue; };
extern int g_0000000141C48F60;   // 0x0000000141C48F60
struct Id_140F9AA20 { int nValue; };
struct sub_0000000140E88A70_Value;
extern sub_0000000140E88A70_Value g_0000000141DCC0C4;   // 0x0000000141DCC0C4

struct Position_140F9AA20
{
    float x, y, z;
};
struct Value_140F9AA20
{
    float a[1];

    Value_140F9AA20() {}
    explicit Value_140F9AA20(float n) { a[0] = n; }
};
// A row of values nStride bytes apart.
template <class T> struct Span_140F9AA20
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    T* End() const { return (T*)((char*)pData + (nStride ? nStride * nCount : (unsigned int)sizeof(T))); }
};
template <class T> inline T* Advance_140F9AA20(T* p, unsigned int nStride) { return (T*)((char*)p + nStride); }

struct Entry_140F9AA20
{
    char unk0x00[8];
    Id_140F9AA20 nId;                           // 0x08
};
struct Table_140F9AA20
{
    Entry_140F9AA20* pEntries;                  // 0x00
    unsigned int nCount;                    // 0x08
};
struct Shape_140F9AA20;
struct Resource_140F9AA20
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual const Table_140F9AA20* GetTable();      // 0x18
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void* GetTransforms();          // 0x58
};
struct Class_140F9AA20
{
    char unk0x00[8];
    int nId;                                // 0x08
};
struct Descriptor_140F9AA20
{
    void* pUnknown00;
    Class_140F9AA20* pClass;                    // 0x08
    char unk0x10[0x10];
    const Shape_140F9AA20* pShape;              // 0x20
    Resource_140F9AA20* pResource;              // 0x28
};
struct Layer_140F9AA20
{
    char unk0x00[0x18];
    Descriptor_140F9AA20* pDescriptor;          // 0x18
};
struct Samplers_140F9AA20
{
    Layer_140F9AA20* pLayer;                    // 0x00
    void* pUnknown08;                       // 0x08
    Id_140F9AA20* pIds;                         // 0x10
    unsigned int nCount;                    // 0x18
};

struct D2UnknownStrc;
D2UnknownStrc* sub_0000000140FA60F0(D2UnknownStrc* pNearest, void* pShape, void* pTransforms, int nIndex);   // 0x0000000140FA60F0
struct Damper_140FA6170
{
    void Reset(float fRate);   // 0x0000000140FA6170
};

// The nearest point of a shape found so far, and the shape it is on.
struct Nearest_140F9AA20
{
    float fDistanceSquared;                 // 0x00
    Value_140F9AA20 vA;                     // 0x04
    Value_140F9AA20 vB;                     // 0x08
    int nUnknown;                           // 0x0C
    const Shape_140F9AA20* pShape;              // 0x10
    void* pTransforms;                      // 0x18
    Index_140F9AA20 nIndex;                     // 0x20

    Nearest_140F9AA20(const Shape_140F9AA20* p, void* q, Index_140F9AA20 n) { sub_0000000140FA60F0((D2UnknownStrc*)this, (void*)p, q, n.nValue); }
    void Reset(float f) { ((Damper_140FA6170*)this)->Reset(f); }
};
void sub_0000000140FA6F90(const Shape_140F9AA20* pShape, const Position_140F9AA20* pPoint, float fRadius, Nearest_140F9AA20* pNearest);   // 0x0000000140FA6F90

inline Index_140F9AA20 FindId_140F9AA20(const Table_140F9AA20* pTable, Id_140F9AA20 nId)
{
    if (nId.nValue)
    {
        for (unsigned int i = 0; i < pTable->nCount; ++i)
        {
            if (nId.nValue == pTable->pEntries[i].nId.nValue)
                return Index_140F9AA20{(int)i};
        }
    }
    return (*(Index_140F9AA20*)&g_0000000141C48F60);
}

// Finds the nearest point of the sampler's shape for each position, within that position's radius, and writes its
// second value; clears the output when there is no such shape.
// 0x0000000140F9AA20
void sub_0000000140F9AA20(Span_140F9AA20<Value_140F9AA20>* pOut, const Samplers_140F9AA20* pSamplers, const Span_140F9AA20<const Position_140F9AA20>* pPositions, const Span_140F9AA20<const float>* pRadii, unsigned int nSampler)
{
    if (!pSamplers || !pSamplers->pLayer || !pSamplers->pUnknown08 || nSampler >= pSamplers->nCount)
    {
        sub_0000000140F9E580((OtherSpan_140F9AA20*)pOut);
        return;
    }
    const Descriptor_140F9AA20* pDescriptor = pSamplers->pLayer->pDescriptor;
    Id_140F9AA20 nId = pSamplers->pIds[nSampler];
    if (pDescriptor && (*(int*)&g_0000000141DCC0C4) == pDescriptor->pClass->nId)
    {
        const Shape_140F9AA20* pShape = pDescriptor->pShape;
        if (pShape)
        {
            void* pTransforms = pDescriptor->pResource->GetTransforms();
            Index_140F9AA20 nIndex = FindId_140F9AA20(pDescriptor->pResource->GetTable(), nId);
            if (nIndex.nValue != (*(Index_140F9AA20*)&g_0000000141C48F60).nValue)
            {
                Value_140F9AA20* pTo = pOut->pData;
                Value_140F9AA20* const pEnd = pOut->End();
                const Position_140F9AA20* pFrom = pPositions->pData;
                const float* pRadius = pRadii->pData;
                Nearest_140F9AA20 tNearest(pShape, pTransforms, nIndex);
                while (pTo < pEnd)
                {
                    tNearest.Reset(*pRadius);
                    sub_0000000140FA6F90(pShape, pFrom, *pRadius, &tNearest);
                    *pTo = tNearest.vB;
                    ++pTo;
                    pFrom = Advance_140F9AA20(pFrom, pPositions->nStride);
                    pRadius = Advance_140F9AA20(pRadius, pRadii->nStride);
                }
                return;
            }
        }
    }
    sub_0000000140F9E580((Buf*)pOut);
}
