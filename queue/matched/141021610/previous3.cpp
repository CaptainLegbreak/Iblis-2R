struct Buf1410234E0;
void sub_00000001410234E0(Buf1410234E0* pSpan);   // 0x00000001410234E0
struct OtherSpan_141021610;
void sub_00000001410234E0(OtherSpan_141021610* pSpan);   // 0x00000001410234E0
// iblis: differs the original keeps two separate calls to one address, as two folded instances of a template would; with one name the compiler merges them

struct Index_141021610 { int nValue; };
extern int g_0000000141D38140;   // 0x0000000141D38140
// iblis: differs the "not found" index is an index object, not a plain int
struct Id_141021610 { int nValue; };
struct sub_0000000140F0CDA0_Value;
extern sub_0000000140F0CDA0_Value g_0000000141EBB498;   // 0x0000000141EBB498
// iblis: differs only the 32-bit id is read here

struct Position_141020A30
{
    float x, y, z;
};
struct Value_141021610
{
    float a[4];

    Value_141021610() {}
    explicit Value_141021610(float n) { a[0] = n; a[1] = n; a[2] = n; a[3] = n; }
};
// A row of values nStride bytes apart.
template <class T> struct Span_141021610
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    T* End() const { return (T*)((char*)pData + (nStride ? nStride * nCount : (unsigned int)sizeof(T))); }
};
template <class T> inline T* Advance_141021610(T* p, unsigned int nStride) { return (T*)((char*)p + nStride); }

struct Entry_141021610
{
    char unk0x00[8];
    Id_141021610 nId;                           // 0x08
};
struct Table_141021610
{
    Entry_141021610* pEntries;                  // 0x00
    unsigned int nCount;                    // 0x08
};
struct Shape_141020A30;
struct Resource_141021610
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual const Table_141021610* GetTable();      // 0x18
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void* GetTransforms();          // 0x58
};
struct Class_141021610
{
    char unk0x00[8];
    int nId;                                // 0x08
};
struct Descriptor_141021610
{
    void* pUnknown00;
    Class_141021610* pClass;                    // 0x08
    char unk0x10[0x10];
    const Shape_141020A30* pShape;              // 0x20
    Resource_141021610* pResource;              // 0x28
};
struct Layer_141021610
{
    char unk0x00[0x18];
    Descriptor_141021610* pDescriptor;          // 0x18
};
struct Samplers_141021610
{
    Layer_141021610* pLayer;                    // 0x00
    void* pUnknown08;                       // 0x08
    Id_141021610* pIds;                         // 0x10
    unsigned int nCount;                    // 0x18
};

// The verified body of the constructor stands in the unit: the original's compiler knew which registers it leaves alone.
struct S { void* p[5]; void* a; void* b; int n; };
// 0x000000014102A360
static __declspec(noinline) S* sub_000000014102A360(S* s, void* a, void* b, int n)
{
    s->p[0] = 0;
    s->p[1] = 0;
    s->a = a;
    s->p[2] = 0;
    s->p[3] = 0;
    s->p[4] = 0;
    s->b = b;
    s->n = n;
    return s;
}
struct Returned_141021610 { float a[4]; };
extern float g_0000000142068548;   // 0x0000000142068548
// 0x000000014102A540
static __declspec(noinline) Returned_141021610 sub_000000014102A540()
{
    Returned_141021610 t;
    float v = g_0000000142068548;
    t.a[0] = v;
    t.a[1] = v;
    t.a[2] = v;
    t.a[3] = v;
    return t;
}
extern float g_00000001426219F0;   // 0x00000001426219F0
// 0x000000014102A560
static __declspec(noinline) Returned_141021610 sub_000000014102A560()
{
    Returned_141021610 t;
    float v = g_00000001426219F0;
    t.a[0] = v;
    t.a[1] = v;
    t.a[2] = v;
    t.a[3] = v;
    return t;
}
// iblis: differs the verified fillers, called as functions that return the vector by value

// The nearest point of a shape found so far, and the shape it is on.
struct Nearest_141020A30
{
    float fDistanceSquared;                 // 0x00
    Value_141021610 vA;                     // 0x04
    Value_141021610 vB;                     // 0x14
    int fUnknown;                           // 0x24
    const Shape_141020A30* pShape;              // 0x28
    void* pTransforms;                      // 0x30
    Index_141021610 nIndex;                     // 0x38

    Nearest_141020A30(const Shape_141020A30* p, void* q, Index_141021610 n) { sub_000000014102A360((S*)this, (void*)p, q, n.nValue); }
    void Reset(float f) { fDistanceSquared = f; (Returned_141021610&)vA = sub_000000014102A540(); (Returned_141021610&)vB = sub_000000014102A560(); fUnknown = 0; }
};
void sub_000000014102E460(const Shape_141020A30* pShape, const Position_141020A30* pPoint, float fRadius, Nearest_141020A30* pNearest);   // 0x000000014102E460

inline Index_141021610 FindId_141021610(const Table_141021610* pTable, Id_141021610 nId)
{
    if (nId.nValue)
    {
        for (unsigned int i = 0; i < pTable->nCount; ++i)
        {
            if (nId.nValue == pTable->pEntries[i].nId.nValue)
                return Index_141021610{(int)i};
        }
    }
    return (*(Index_141021610*)&g_0000000141D38140);
}

// Finds the nearest point of the sampler's shape for each position, within that position's radius, and writes its
// second value; clears the output when there is no such shape.
// 0x0000000141021610
void sub_0000000141021610(Span_141021610<Value_141021610>* pOut, const Samplers_141021610* pSamplers, const Span_141021610<const Position_141020A30>* pPositions, const Span_141021610<const float>* pRadii, unsigned int nSampler)
{
    if (!pSamplers || !pSamplers->pLayer || !pSamplers->pUnknown08 || nSampler >= pSamplers->nCount)
    {
        sub_00000001410234E0((OtherSpan_141021610*)pOut);
        return;
    }
    const Descriptor_141021610* pDescriptor = pSamplers->pLayer->pDescriptor;
    Id_141021610 nId = pSamplers->pIds[nSampler];
    if (pDescriptor && (*(int*)&g_0000000141EBB498) == pDescriptor->pClass->nId)
    {
        const Shape_141020A30* pShape = pDescriptor->pShape;
        if (pShape)
        {
            void* pTransforms = pDescriptor->pResource->GetTransforms();
            Index_141021610 nIndex = FindId_141021610(pDescriptor->pResource->GetTable(), nId);
            if (nIndex.nValue != (*(Index_141021610*)&g_0000000141D38140).nValue)
            {
                Value_141021610* pTo = pOut->pData;
                Value_141021610* const pEnd = pOut->End();
                const Position_141020A30* pFrom = pPositions->pData;
                const float* pRadius = pRadii->pData;
                Nearest_141020A30 tNearest(pShape, pTransforms, nIndex);
                while (pTo < pEnd)
                {
                    tNearest.Reset(*pRadius * *pRadius);
                    sub_000000014102E460(pShape, pFrom, *pRadius, &tNearest);
                    *pTo = tNearest.vB;
                    ++pTo;
                    pFrom = Advance_141021610(pFrom, pPositions->nStride);
                    pRadius = Advance_141021610(pRadius, pRadii->nStride);
                }
                return;
            }
        }
    }
    sub_00000001410234E0((Buf1410234E0*)pOut);
}
