struct Buf1410230B0;
void sub_00000001410230B0(Buf1410230B0* pSpan);   // 0x00000001410230B0
struct OtherSpan_141021410;
void sub_00000001410230B0(OtherSpan_141021410* pSpan);   // 0x00000001410230B0
// iblis: differs the original keeps two separate calls to one address, as two folded instances of a template would; with one name the compiler merges them

struct Index_141021410 { int nValue; };
extern int g_0000000141D38140;   // 0x0000000141D38140
// iblis: differs the "not found" index is an index object, not a plain int
struct Id_141021410 { int nValue; };
struct sub_0000000140F0CDA0_Value;
extern sub_0000000140F0CDA0_Value g_0000000141EBB498;   // 0x0000000141EBB498
// iblis: differs only the 32-bit id is read here

struct Position_141020830
{
    float x, y, z;
};
struct Value_141021410
{
    float a[3];

    Value_141021410() {}
    explicit Value_141021410(float n) { a[0] = n; a[1] = n; a[2] = n; }
};
// A row of values nStride bytes apart.
template <class T> struct Span_141021410
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    T* End() const { return (T*)((char*)pData + (nStride ? nStride * nCount : (unsigned int)sizeof(T))); }
};
template <class T> inline T* Advance_141021410(T* p, unsigned int nStride) { return (T*)((char*)p + nStride); }

struct Entry_141021410
{
    char unk0x00[8];
    Id_141021410 nId;                           // 0x08
};
struct Table_141021410
{
    Entry_141021410* pEntries;                  // 0x00
    unsigned int nCount;                    // 0x08
};
struct Shape_141020830;
struct Resource_141021410
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual const Table_141021410* GetTable();      // 0x18
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void* GetTransforms();          // 0x58
};
struct Class_141021410
{
    char unk0x00[8];
    int nId;                                // 0x08
};
struct Descriptor_141021410
{
    void* pUnknown00;
    Class_141021410* pClass;                    // 0x08
    char unk0x10[0x10];
    const Shape_141020830* pShape;              // 0x20
    Resource_141021410* pResource;              // 0x28
};
struct Layer_141021410
{
    char unk0x00[0x18];
    Descriptor_141021410* pDescriptor;          // 0x18
};
struct Samplers_141021410
{
    Layer_141021410* pLayer;                    // 0x00
    void* pUnknown08;                       // 0x08
    Id_141021410* pIds;                         // 0x10
    unsigned int nCount;                    // 0x18
};

// The verified body of the constructor stands in the unit: the original's compiler knew which registers it leaves alone.
struct S { void* p[4]; void* a; void* b; int n; };
// 0x000000014102A390
static __declspec(noinline) S* sub_000000014102A390(S* s, void* a, void* b, int n)
{
    s->a = a;
    s->p[0] = 0;
    s->p[1] = 0;
    s->p[2] = 0;
    s->p[3] = 0;
    s->b = b;
    s->n = n;
    return s;
}
struct Returned_141021410 { float a[3]; };
extern float g_0000000142068548;   // 0x0000000142068548
// 0x0000000141022680
static __declspec(noinline) Returned_141021410 sub_0000000141022680()
{
    Returned_141021410 t;
    float v = g_0000000142068548;
    t.a[0] = v;
    t.a[1] = v;
    t.a[2] = v;
    return t;
}
extern float g_00000001426219F0;   // 0x00000001426219F0
// 0x000000014102A5A0
static __declspec(noinline) Returned_141021410 sub_000000014102A5A0()
{
    Returned_141021410 t;
    float v = g_00000001426219F0;
    t.a[0] = v;
    t.a[1] = v;
    t.a[2] = v;
    return t;
}
// iblis: differs the verified fillers, called as functions that return the vector by value

// The nearest point of a shape found so far, and the shape it is on.
struct Nearest_141020830
{
    float fDistanceSquared;                 // 0x00
    Value_141021410 vA;                     // 0x04
    Value_141021410 vB;                     // 0x10
    int fUnknown;                           // 0x1C
    const Shape_141020830* pShape;              // 0x20
    void* pTransforms;                      // 0x28
    Index_141021410 nIndex;                     // 0x30

    Nearest_141020830(const Shape_141020830* p, void* q, Index_141021410 n) { sub_000000014102A390((S*)this, (void*)p, q, n.nValue); }
    void Reset(float f) { fDistanceSquared = f; (Returned_141021410&)vA = sub_0000000141022680(); (Returned_141021410&)vB = sub_000000014102A5A0(); fUnknown = 0; }
};
void sub_000000014102DF70(const Shape_141020830* pShape, const Position_141020830* pPoint, float fRadius, Nearest_141020830* pNearest);   // 0x000000014102DF70

inline Index_141021410 FindId_141021410(const Table_141021410* pTable, Id_141021410 nId)
{
    if (nId.nValue)
    {
        for (unsigned int i = 0; i < pTable->nCount; ++i)
        {
            if (nId.nValue == pTable->pEntries[i].nId.nValue)
                return Index_141021410{(int)i};
        }
    }
    return (*(Index_141021410*)&g_0000000141D38140);
}

// Finds the nearest point of the sampler's shape for each position, within that position's radius, and writes its
// second value; clears the output when there is no such shape.
// 0x0000000141021410
void sub_0000000141021410(Span_141021410<Value_141021410>* pOut, const Samplers_141021410* pSamplers, const Span_141021410<const Position_141020830>* pPositions, const Span_141021410<const float>* pRadii, unsigned int nSampler)
{
    if (!pSamplers || !pSamplers->pLayer || !pSamplers->pUnknown08 || nSampler >= pSamplers->nCount)
    {
        sub_00000001410230B0((OtherSpan_141021410*)pOut);
        return;
    }
    const Descriptor_141021410* pDescriptor = pSamplers->pLayer->pDescriptor;
    Id_141021410 nId = pSamplers->pIds[nSampler];
    if (pDescriptor && (*(int*)&g_0000000141EBB498) == pDescriptor->pClass->nId)
    {
        const Shape_141020830* pShape = pDescriptor->pShape;
        if (pShape)
        {
            void* pTransforms = pDescriptor->pResource->GetTransforms();
            Index_141021410 nIndex = FindId_141021410(pDescriptor->pResource->GetTable(), nId);
            if (nIndex.nValue != (*(Index_141021410*)&g_0000000141D38140).nValue)
            {
                Value_141021410* pTo = pOut->pData;
                Value_141021410* const pEnd = pOut->End();
                const Position_141020830* pFrom = pPositions->pData;
                const float* pRadius = pRadii->pData;
                Nearest_141020830 tNearest(pShape, pTransforms, nIndex);
                while (pTo < pEnd)
                {
                    tNearest.Reset(*pRadius * *pRadius);
                    sub_000000014102DF70(pShape, pFrom, *pRadius, &tNearest);
                    *pTo = tNearest.vB;
                    ++pTo;
                    pFrom = Advance_141021410(pFrom, pPositions->nStride);
                    pRadius = Advance_141021410(pRadius, pRadii->nStride);
                }
                return;
            }
        }
    }
    sub_00000001410230B0((Buf1410230B0*)pOut);
}
