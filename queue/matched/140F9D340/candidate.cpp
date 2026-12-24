struct Buf1410234E0;
void sub_0000000140F9F210(Buf1410234E0* pSpan);   // 0x0000000140F9F210
struct OtherSpan_140F9D340;
void sub_0000000140F9F210(OtherSpan_140F9D340* pSpan);   // 0x0000000140F9F210
// iblis: differs the original keeps two separate calls to one address, as two folded instances of a template would; with one name the compiler merges them

struct Index_140F9D340 { int nValue; };
extern int g_0000000141C48F60;   // 0x0000000141C48F60
struct Id_140F9D340 { int nValue; };
struct sub_0000000140E88A70_Value;
extern sub_0000000140E88A70_Value g_0000000141DCC0C4;   // 0x0000000141DCC0C4

struct Position_140F9C760
{
    float x, y, z;
};
struct Value_140F9D340
{
    float a[4];

    Value_140F9D340() {}
    explicit Value_140F9D340(float n) { a[0] = n; a[1] = n; a[2] = n; a[3] = n; }
};
// A row of values nStride bytes apart.
template <class T> struct Span_140F9D340
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    T* End() const { return (T*)((char*)pData + (nStride ? nStride * nCount : (unsigned int)sizeof(T))); }
};
template <class T> inline T* Advance_140F9D340(T* p, unsigned int nStride) { return (T*)((char*)p + nStride); }

struct Entry_140F9D340
{
    char unk0x00[8];
    Id_140F9D340 nId;                           // 0x08
};
struct Table_140F9D340
{
    Entry_140F9D340* pEntries;                  // 0x00
    unsigned int nCount;                    // 0x08
};
struct Shape_140F9C760;
struct Resource_140F9D340
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual const Table_140F9D340* GetTable();      // 0x18
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void* GetTransforms();          // 0x58
};
struct Class_140F9D340
{
    char unk0x00[8];
    int nId;                                // 0x08
};
struct Descriptor_140F9D340
{
    void* pUnknown00;
    Class_140F9D340* pClass;                    // 0x08
    char unk0x10[0x10];
    const Shape_140F9C760* pShape;              // 0x20
    Resource_140F9D340* pResource;              // 0x28
};
struct Layer_140F9D340
{
    char unk0x00[0x18];
    Descriptor_140F9D340* pDescriptor;          // 0x18
};
struct Samplers_140F9D340
{
    Layer_140F9D340* pLayer;                    // 0x00
    void* pUnknown08;                       // 0x08
    Id_140F9D340* pIds;                         // 0x10
    unsigned int nCount;                    // 0x18
};

// The verified body of the constructor stands in the unit: the original's compiler knew which registers it leaves alone.
struct S { void* p[5]; void* a; void* b; int n; };
// 0x0000000140FA6090
static __declspec(noinline) S* sub_0000000140FA6090(S* s, void* a, void* b, int n)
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
struct Returned_140F9D340 { float a[4]; };
extern float g_0000000141F78F58;   // 0x0000000141F78F58
// 0x0000000140FA6270
static __declspec(noinline) Returned_140F9D340 sub_0000000140FA6270()
{
    Returned_140F9D340 t;
    float v = g_0000000141F78F58;
    t.a[0] = v;
    t.a[1] = v;
    t.a[2] = v;
    t.a[3] = v;
    return t;
}
extern float g_0000000142531E90;   // 0x0000000142531E90
// 0x0000000140FA6290
static __declspec(noinline) Returned_140F9D340 sub_0000000140FA6290()
{
    Returned_140F9D340 t;
    float v = g_0000000142531E90;
    t.a[0] = v;
    t.a[1] = v;
    t.a[2] = v;
    t.a[3] = v;
    return t;
}
// iblis: differs the verified fillers, called as functions that return the vector by value

// The nearest point of a shape found so far, and the shape it is on.
struct Nearest_140F9C760
{
    float fDistanceSquared;                 // 0x00
    Value_140F9D340 vA;                     // 0x04
    Value_140F9D340 vB;                     // 0x14
    int fUnknown;                           // 0x24
    const Shape_140F9C760* pShape;              // 0x28
    void* pTransforms;                      // 0x30
    Index_140F9D340 nIndex;                     // 0x38

    Nearest_140F9C760(const Shape_140F9C760* p, void* q, Index_140F9D340 n) { sub_0000000140FA6090((S*)this, (void*)p, q, n.nValue); }
    void Reset(float f) { fDistanceSquared = f; (Returned_140F9D340&)vA = sub_0000000140FA6270(); (Returned_140F9D340&)vB = sub_0000000140FA6290(); fUnknown = 0; }
};
void sub_0000000140FAA190(const Shape_140F9C760* pShape, const Position_140F9C760* pPoint, float fRadius, Nearest_140F9C760* pNearest);   // 0x0000000140FAA190

inline Index_140F9D340 FindId_140F9D340(const Table_140F9D340* pTable, Id_140F9D340 nId)
{
    if (nId.nValue)
    {
        for (unsigned int i = 0; i < pTable->nCount; ++i)
        {
            if (nId.nValue == pTable->pEntries[i].nId.nValue)
                return Index_140F9D340{(int)i};
        }
    }
    return (*(Index_140F9D340*)&g_0000000141C48F60);
}

// Finds the nearest point of the sampler's shape for each position, within that position's radius, and writes its
// second value; clears the output when there is no such shape.
// 0x0000000140F9D340
void sub_0000000140F9D340(Span_140F9D340<Value_140F9D340>* pOut, const Samplers_140F9D340* pSamplers, const Span_140F9D340<const Position_140F9C760>* pPositions, const Span_140F9D340<const float>* pRadii, unsigned int nSampler)
{
    if (!pSamplers || !pSamplers->pLayer || !pSamplers->pUnknown08 || nSampler >= pSamplers->nCount)
    {
        sub_0000000140F9F210((OtherSpan_140F9D340*)pOut);
        return;
    }
    const Descriptor_140F9D340* pDescriptor = pSamplers->pLayer->pDescriptor;
    Id_140F9D340 nId = pSamplers->pIds[nSampler];
    if (pDescriptor && (*(int*)&g_0000000141DCC0C4) == pDescriptor->pClass->nId)
    {
        const Shape_140F9C760* pShape = pDescriptor->pShape;
        if (pShape)
        {
            void* pTransforms = pDescriptor->pResource->GetTransforms();
            Index_140F9D340 nIndex = FindId_140F9D340(pDescriptor->pResource->GetTable(), nId);
            if (nIndex.nValue != (*(Index_140F9D340*)&g_0000000141C48F60).nValue)
            {
                Value_140F9D340* pTo = pOut->pData;
                Value_140F9D340* const pEnd = pOut->End();
                const Position_140F9C760* pFrom = pPositions->pData;
                const float* pRadius = pRadii->pData;
                Nearest_140F9C760 tNearest(pShape, pTransforms, nIndex);
                while (pTo < pEnd)
                {
                    tNearest.Reset(*pRadius * *pRadius);
                    sub_0000000140FAA190(pShape, pFrom, *pRadius, &tNearest);
                    *pTo = tNearest.vB;
                    ++pTo;
                    pFrom = Advance_140F9D340(pFrom, pPositions->nStride);
                    pRadius = Advance_140F9D340(pRadius, pRadii->nStride);
                }
                return;
            }
        }
    }
    sub_0000000140F9F210((Buf1410234E0*)pOut);
}
