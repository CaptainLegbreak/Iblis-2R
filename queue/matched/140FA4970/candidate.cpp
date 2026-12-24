extern float g_0000000141F78F58;   // 0x0000000141F78F58

// 0x0000000140FA6250
static __declspec(noinline) float* sub_0000000140FA6250(float* pResult)
{
    *pResult = g_0000000141F78F58;
    return pResult;
}

extern float g_0000000142531E90;   // 0x0000000142531E90

// 0x0000000140FA6260
static __declspec(noinline) float* sub_0000000140FA6260(float* pResult)
{
    *pResult = g_0000000142531E90;
    return pResult;
}

struct Index_140FA4970 { int nValue; };
extern int g_0000000141C48F60;   // 0x0000000141C48F60
struct Id_140FA4970 { int nValue; };
struct sub_0000000140E88A70_Value;
extern sub_0000000140E88A70_Value g_0000000141DCC0C4;   // 0x0000000141DCC0C4

struct Position_140FA4600
{
    float x, y, z;
};
struct Value_140FA4970
{
    float a[1];

    Value_140FA4970() {}
    explicit Value_140FA4970(float n) { a[0] = n; }
};
// A row of values nStride bytes apart.
template <class T> struct Span_140FA4970
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    T* End() const { return (T*)((char*)pData + (nStride ? nStride * nCount : (unsigned int)sizeof(T))); }
};
template <class T> inline T* Advance_140FA4970(T* p, unsigned int nStride) { return (T*)((char*)p + nStride); }

struct Entry_140FA4970
{
    char unk0x00[8];
    Id_140FA4970 nId;                           // 0x08
};
struct Table_140FA4970
{
    Entry_140FA4970* pEntries;                  // 0x00
    unsigned int nCount;                    // 0x08
};
struct Shape_140FA4600;
struct Resource_140FA4970
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual const Table_140FA4970* GetTable();      // 0x18
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void* GetTransforms();          // 0x58
};
struct Class_140FA4970
{
    char unk0x00[8];
    int nId;                                // 0x08
};
struct Descriptor_140FA4970
{
    void* pUnknown00;
    Class_140FA4970* pClass;                    // 0x08
    char unk0x10[0x10];
    const Shape_140FA4600* pShape;              // 0x20
    Resource_140FA4970* pResource;              // 0x28
};
struct Layer_140FA4970
{
    char unk0x00[0x18];
    Descriptor_140FA4970* pDescriptor;          // 0x18
};
struct Samplers_140FA4970
{
    Layer_140FA4970* pLayer;                    // 0x00
    void* pUnknown08;                       // 0x08
    Id_140FA4970* pIds;                         // 0x10
    unsigned int nCount;                    // 0x18
};

struct D2UnknownStrc;
D2UnknownStrc* sub_0000000140FA60F0(D2UnknownStrc* pNearest, void* pShape, void* pTransforms, int nIndex);   // 0x0000000140FA60F0

// The nearest point of a shape found so far, and the shape it is on.
struct Nearest_140FA4600
{
    float fDistanceSquared;                 // 0x00
    Value_140FA4970 vA;                     // 0x04
    Value_140FA4970 vB;                     // 0x08
    float fUnknown;                         // 0x0C
    const Shape_140FA4600* pShape;              // 0x10
    void* pTransforms;                      // 0x18
    Index_140FA4970 nIndex;                     // 0x20

    Nearest_140FA4600(const Shape_140FA4600* p, void* q, Index_140FA4970 n) { sub_0000000140FA60F0((D2UnknownStrc*)this, (void*)p, q, n.nValue); }
    void Reset(float f) { fDistanceSquared = f; float t1; vA = *(const Value_140FA4970*)sub_0000000140FA6250(&t1); float t2; vB = *(const Value_140FA4970*)sub_0000000140FA6260(&t2); fUnknown = 0; }
};
void sub_0000000140FA9370(const Shape_140FA4600* pShape, const Position_140FA4600* pPoint, float fRadius, Nearest_140FA4600* pNearest);   // 0x0000000140FA9370

inline Index_140FA4970 FindId_140FA4970(const Table_140FA4970* pTable, Id_140FA4970 nId)
{
    if (nId.nValue)
    {
        for (unsigned int i = 0; i < pTable->nCount; ++i)
        {
            if (nId.nValue == pTable->pEntries[i].nId.nValue)
                return Index_140FA4970{(int)i};
        }
    }
    return (*(Index_140FA4970*)&g_0000000141C48F60);
}

// Finds the nearest point of the sampler's shape for each position, within that position's radius, and writes its
// second value; false when there is no such shape.
// 0x0000000140FA4970
bool sub_0000000140FA4970(Span_140FA4970<Value_140FA4970>* pOut, const Samplers_140FA4970* pSamplers, const Span_140FA4970<const Position_140FA4600>* pPositions, const Span_140FA4970<const float>* pRadii, Id_140FA4970 nId)
{
    if (!pSamplers || !pSamplers->pLayer || !pSamplers->pUnknown08)
        return false;
    const Descriptor_140FA4970* pDescriptor = pSamplers->pLayer->pDescriptor;
    if (!pDescriptor || (*(int*)&g_0000000141DCC0C4) != pDescriptor->pClass->nId)
        return false;
    const Shape_140FA4600* pShape = pDescriptor->pShape;
    if (!pShape)
        return false;
    void* pTransforms = pDescriptor->pResource->GetTransforms();
    Index_140FA4970 nIndex = FindId_140FA4970(pDescriptor->pResource->GetTable(), nId);
    if (nIndex.nValue == (*(Index_140FA4970*)&g_0000000141C48F60).nValue)
        return false;
    Value_140FA4970* pTo = pOut->pData;
    Value_140FA4970* const pEnd = pOut->End();
    const Position_140FA4600* pFrom = pPositions->pData;
    const float* pRadius = pRadii->pData;
    Nearest_140FA4600 tNearest(pShape, pTransforms, nIndex);
    while (pTo < pEnd)
    {
        tNearest.Reset(*pRadius * *pRadius);
        sub_0000000140FA9370(pShape, pFrom, *pRadius, &tNearest);
        *pTo = tNearest.vB;
        ++pTo;
        pFrom = Advance_140FA4970(pFrom, pPositions->nStride);
        pRadius = Advance_140FA4970(pRadius, pRadii->nStride);
    }
    return true;
}
