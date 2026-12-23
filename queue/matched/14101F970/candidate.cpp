struct Buf;
void sub_0000000141022850(Buf* pSpan);   // 0x0000000141022850
struct OtherSpan_14101F970;
void sub_0000000141022850(OtherSpan_14101F970* pSpan);   // 0x0000000141022850
// iblis: differs the original keeps two separate calls to one address, as two folded instances of a template would; with one name the compiler merges them

struct Index_14101F970 { int nValue; };
extern int g_0000000141D38140;   // 0x0000000141D38140
// iblis: differs the "not found" index is an index object, not a plain int
struct Id_14101F970 { int nValue; };
struct sub_0000000140F0CDA0_Value;
extern sub_0000000140F0CDA0_Value g_0000000141EBB498;   // 0x0000000141EBB498
// iblis: differs only the 32-bit id is read here

struct Position_14101ECF0
{
    float x, y, z;
};
struct Value_14101F970
{
    float a[1];

    Value_14101F970() {}
    explicit Value_14101F970(float n) { a[0] = n; }
};
// A row of values nStride bytes apart.
template <class T> struct Span_14101F970
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    T* End() const { return (T*)((char*)pData + (nStride ? nStride * nCount : (unsigned int)sizeof(T))); }
};
template <class T> inline T* Advance_14101F970(T* p, unsigned int nStride) { return (T*)((char*)p + nStride); }

struct Entry_14101F970
{
    char unk0x00[8];
    Id_14101F970 nId;                           // 0x08
};
struct Table_14101F970
{
    Entry_14101F970* pEntries;                  // 0x00
    unsigned int nCount;                    // 0x08
};
struct Shape_14101ECF0;
struct Resource_14101F970
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual const Table_14101F970* GetTable();      // 0x18
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void* GetTransforms();          // 0x58
};
struct Class_14101F970
{
    char unk0x00[8];
    int nId;                                // 0x08
};
struct Descriptor_14101F970
{
    void* pUnknown00;
    Class_14101F970* pClass;                    // 0x08
    char unk0x10[0x10];
    const Shape_14101ECF0* pShape;              // 0x20
    Resource_14101F970* pResource;              // 0x28
};
struct Layer_14101F970
{
    char unk0x00[0x18];
    Descriptor_14101F970* pDescriptor;          // 0x18
};
struct Samplers_14101F970
{
    Layer_14101F970* pLayer;                    // 0x00
    void* pUnknown08;                       // 0x08
    Id_14101F970* pIds;                         // 0x10
    unsigned int nCount;                    // 0x18
};

struct D2UnknownStrc;
D2UnknownStrc* sub_000000014102A3C0(D2UnknownStrc* pNearest, void* pShape, void* pTransforms, int nIndex);   // 0x000000014102A3C0
struct Damper_14102A440
{
    void Reset(float fRate);   // 0x000000014102A440
};

// The nearest point of a shape found so far, and the shape it is on.
struct Nearest_14101ECF0
{
    float fDistanceSquared;                 // 0x00
    Value_14101F970 vA;                     // 0x04
    Value_14101F970 vB;                     // 0x08
    int nUnknown;                           // 0x0C
    const Shape_14101ECF0* pShape;              // 0x10
    void* pTransforms;                      // 0x18
    Index_14101F970 nIndex;                     // 0x20

    Nearest_14101ECF0(const Shape_14101ECF0* p, void* q, Index_14101F970 n) { sub_000000014102A3C0((D2UnknownStrc*)this, (void*)p, q, n.nValue); }
    void Reset(float f) { ((Damper_14102A440*)this)->Reset(f); }
};
void sub_000000014102B260(const Shape_14101ECF0* pShape, const Position_14101ECF0* pPoint, float fRadius, Nearest_14101ECF0* pNearest);   // 0x000000014102B260

inline Index_14101F970 FindId_14101F970(const Table_14101F970* pTable, Id_14101F970 nId)
{
    if (nId.nValue)
    {
        for (unsigned int i = 0; i < pTable->nCount; ++i)
        {
            if (nId.nValue == pTable->pEntries[i].nId.nValue)
                return Index_14101F970{(int)i};
        }
    }
    return (*(Index_14101F970*)&g_0000000141D38140);
}

// Finds the nearest point of the sampler's shape for each position, within that position's radius, and writes its
// first value; clears the output when there is no such shape.
// 0x000000014101F970
void sub_000000014101F970(Span_14101F970<Value_14101F970>* pOut, const Samplers_14101F970* pSamplers, const Span_14101F970<const Position_14101ECF0>* pPositions, const Span_14101F970<const float>* pRadii, unsigned int nSampler)
{
    if (!pSamplers || !pSamplers->pLayer || !pSamplers->pUnknown08 || nSampler >= pSamplers->nCount)
    {
        sub_0000000141022850((OtherSpan_14101F970*)pOut);
        return;
    }
    const Descriptor_14101F970* pDescriptor = pSamplers->pLayer->pDescriptor;
    Id_14101F970 nId = pSamplers->pIds[nSampler];
    if (pDescriptor && (*(int*)&g_0000000141EBB498) == pDescriptor->pClass->nId)
    {
        const Shape_14101ECF0* pShape = pDescriptor->pShape;
        if (pShape)
        {
            void* pTransforms = pDescriptor->pResource->GetTransforms();
            Index_14101F970 nIndex = FindId_14101F970(pDescriptor->pResource->GetTable(), nId);
            if (nIndex.nValue != (*(Index_14101F970*)&g_0000000141D38140).nValue)
            {
                Value_14101F970* pTo = pOut->pData;
                Value_14101F970* const pEnd = pOut->End();
                const Position_14101ECF0* pFrom = pPositions->pData;
                const float* pRadius = pRadii->pData;
                Nearest_14101ECF0 tNearest(pShape, pTransforms, nIndex);
                while (pTo < pEnd)
                {
                    tNearest.Reset(*pRadius);
                    sub_000000014102B260(pShape, pFrom, *pRadius, &tNearest);
                    *pTo = tNearest.vA;
                    ++pTo;
                    pFrom = Advance_14101F970(pFrom, pPositions->nStride);
                    pRadius = Advance_14101F970(pRadius, pRadii->nStride);
                }
                return;
            }
        }
    }
    sub_0000000141022850((Buf*)pOut);
}
