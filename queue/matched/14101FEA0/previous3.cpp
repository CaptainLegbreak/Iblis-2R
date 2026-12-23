struct Buf1410234E0;
void sub_00000001410234E0(Buf1410234E0* pSpan);   // 0x00000001410234E0
struct OtherSpan_14101FEA0;
void sub_00000001410234E0(OtherSpan_14101FEA0* pSpan);   // 0x00000001410234E0
// iblis: differs the original keeps two separate calls to one address, as two folded instances of a template would; with one name the compiler merges them

struct Index_14101FEA0 { int nValue; };
extern int g_0000000141D38140;   // 0x0000000141D38140
// iblis: differs the "not found" index is an index object, not a plain int
struct Id_14101FEA0 { int nValue; };
struct sub_0000000140F0CDA0_Value;
extern sub_0000000140F0CDA0_Value g_0000000141EBB498;   // 0x0000000141EBB498
// iblis: differs only the 32-bit id is read here

struct Position_14101F220
{
    float x, y, z;
};
struct Value_14101FEA0
{
    float a[4];

    Value_14101FEA0() {}
    explicit Value_14101FEA0(float n) { a[0] = n; a[1] = n; a[2] = n; a[3] = n; }
};
// A row of values nStride bytes apart.
template <class T> struct Span_14101FEA0
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    T* End() const { return (T*)((char*)pData + (nStride ? nStride * nCount : (unsigned int)sizeof(T))); }
};
template <class T> inline T* Advance_14101FEA0(T* p, unsigned int nStride) { return (T*)((char*)p + nStride); }

struct Entry_14101FEA0
{
    char unk0x00[8];
    Id_14101FEA0 nId;                           // 0x08
};
struct Table_14101FEA0
{
    Entry_14101FEA0* pEntries;                  // 0x00
    unsigned int nCount;                    // 0x08
};
struct Shape_14101F220;
struct Resource_14101FEA0
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual const Table_14101FEA0* GetTable();      // 0x18
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void* GetTransforms();          // 0x58
};
struct Class_14101FEA0
{
    char unk0x00[8];
    int nId;                                // 0x08
};
struct Descriptor_14101FEA0
{
    void* pUnknown00;
    Class_14101FEA0* pClass;                    // 0x08
    char unk0x10[0x10];
    const Shape_14101F220* pShape;              // 0x20
    Resource_14101FEA0* pResource;              // 0x28
};
struct Layer_14101FEA0
{
    char unk0x00[0x18];
    Descriptor_14101FEA0* pDescriptor;          // 0x18
};
struct Samplers_14101FEA0
{
    Layer_14101FEA0* pLayer;                    // 0x00
    void* pUnknown08;                       // 0x08
    Id_14101FEA0* pIds;                         // 0x10
    unsigned int nCount;                    // 0x18
};

void sub_000000014102A360(void* pNearest, void* pShape, void* pTransforms, int nIndex);   // 0x000000014102A360
// iblis: differs the verified constructor, called as a function
struct Obj_14102A3E0;
void sub_000000014102A3E0(Obj_14102A3E0* pNearest, float fRadius);   // 0x000000014102A3E0

// The nearest point of a shape found so far, and the shape it is on.
struct Nearest_14101F220
{
    float fDistanceSquared;                 // 0x00
    Value_14101FEA0 vA;                     // 0x04
    Value_14101FEA0 vB;                     // 0x14
    int nUnknown;                           // 0x24
    const Shape_14101F220* pShape;              // 0x28
    void* pTransforms;                      // 0x30
    Index_14101FEA0 nIndex;                     // 0x38

    Nearest_14101F220(const Shape_14101F220* p, void* q, Index_14101FEA0 n) { sub_000000014102A360(this, (void*)p, q, n.nValue); }
    void Reset(float f) { sub_000000014102A3E0((Obj_14102A3E0*)this, f); }
};
void sub_000000014102C0E0(const Shape_14101F220* pShape, const Position_14101F220* pPoint, float fRadius, Nearest_14101F220* pNearest);   // 0x000000014102C0E0

inline Index_14101FEA0 FindId_14101FEA0(const Table_14101FEA0* pTable, Id_14101FEA0 nId)
{
    if (nId.nValue)
    {
        for (unsigned int i = 0; i < pTable->nCount; ++i)
        {
            if (nId.nValue == pTable->pEntries[i].nId.nValue)
                return Index_14101FEA0{(int)i};
        }
    }
    return (*(Index_14101FEA0*)&g_0000000141D38140);
}

// Finds the nearest point of the sampler's shape for each position, within that position's radius, and writes its
// first value; clears the output when there is no such shape.
// 0x000000014101FEA0
void sub_000000014101FEA0(Span_14101FEA0<Value_14101FEA0>* pOut, const Samplers_14101FEA0* pSamplers, const Span_14101FEA0<const Position_14101F220>* pPositions, const Span_14101FEA0<const float>* pRadii, unsigned int nSampler)
{
    if (!pSamplers || !pSamplers->pLayer || !pSamplers->pUnknown08 || nSampler >= pSamplers->nCount)
    {
        sub_00000001410234E0((OtherSpan_14101FEA0*)pOut);
        return;
    }
    const Descriptor_14101FEA0* pDescriptor = pSamplers->pLayer->pDescriptor;
    Id_14101FEA0 nId = pSamplers->pIds[nSampler];
    if (pDescriptor && (*(int*)&g_0000000141EBB498) == pDescriptor->pClass->nId)
    {
        const Shape_14101F220* pShape = pDescriptor->pShape;
        if (pShape)
        {
            void* pTransforms = pDescriptor->pResource->GetTransforms();
            Index_14101FEA0 nIndex = FindId_14101FEA0(pDescriptor->pResource->GetTable(), nId);
            if (nIndex.nValue != (*(Index_14101FEA0*)&g_0000000141D38140).nValue)
            {
                Value_14101FEA0* pTo = pOut->pData;
                Value_14101FEA0* const pEnd = pOut->End();
                const Position_14101F220* pFrom = pPositions->pData;
                const float* pRadius = pRadii->pData;
                Nearest_14101F220 tNearest(pShape, pTransforms, nIndex);
                while (pTo < pEnd)
                {
                    tNearest.Reset(*pRadius);
                    sub_000000014102C0E0(pShape, pFrom, *pRadius, &tNearest);
                    *pTo = tNearest.vA;
                    ++pTo;
                    pFrom = Advance_14101FEA0(pFrom, pPositions->nStride);
                    pRadius = Advance_14101FEA0(pRadius, pRadii->nStride);
                }
                return;
            }
        }
    }
    sub_00000001410234E0((Buf1410234E0*)pOut);
}
