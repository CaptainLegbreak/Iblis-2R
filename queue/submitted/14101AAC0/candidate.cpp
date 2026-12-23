struct Index_14101AAC0 { int nValue; };
extern int g_0000000141D38140;   // 0x0000000141D38140
struct Id_14101AAC0 { int nValue; };
struct sub_0000000140F0CDA0_Value;
extern sub_0000000140F0CDA0_Value g_0000000141EBB498;   // 0x0000000141EBB498

struct Vector3_140932EE0
{
    float x, y, z;
};
struct Value_14101AAC0
{
    float a[3];

    Value_14101AAC0() {}
    explicit Value_14101AAC0(float n) { a[0] = n; a[1] = n; a[2] = n; }
};
// A row of values nStride bytes apart.
template <class T> struct Span_14101AAC0
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    unsigned int GetSize() const { return nStride ? nStride * nCount : (unsigned int)sizeof(T); }
    T* End() const { return (T*)((char*)pData + GetSize()); }
};
template <class T> inline T* Advance_14101AAC0(T* p, unsigned int nStride) { return (T*)((char*)p + nStride); }

struct Entry_14101AAC0
{
    char unk0x00[8];
    Id_14101AAC0 nId;                           // 0x08
};
struct Table_14101AAC0
{
    Entry_14101AAC0* pEntries;                  // 0x00
    unsigned int nCount;                    // 0x08
};
struct PointGrid_14102AF00;
struct Resource_14101AAC0
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual const Table_14101AAC0* GetTable();      // 0x18
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void* GetTransforms();          // 0x58
};
struct Class_14101AAC0
{
    char unk0x00[8];
    int nId;                                // 0x08
};
struct Descriptor_14101AAC0
{
    void* pUnknown00;
    Class_14101AAC0* pClass;                    // 0x08
    char unk0x10[0x10];
    const PointGrid_14102AF00* pShape;              // 0x20
    Resource_14101AAC0* pResource;              // 0x28
};
struct Layer_14101AAC0
{
    char unk0x00[0x18];
    Descriptor_14101AAC0* pDescriptor;          // 0x18
};
struct Samplers_14101AAC0
{
    Layer_14101AAC0* pLayer;                    // 0x00
    void* pUnknown08;                       // 0x08
    Id_14101AAC0* pIds;                         // 0x10
    unsigned int nCount;                    // 0x18
};

struct D2RecordStrc
{
    float fDistanceSquared;                 // 0x00
    Value_14101AAC0 vA;                     // 0x04
    int nC;                                 // 0x10
    const PointGrid_14102AF00* pShape;      // 0x18
    void* pTransforms;                      // 0x20
    int nIndex;                             // 0x28

    D2RecordStrc(const PointGrid_14102AF00* pFirst, void* pSecond, int nValue);   // 0x000000014101CFA0
};
struct Shape_14101CF60;
void sub_000000014101CF60(Shape_14101CF60* pShape, float fRadius);   // 0x000000014101CF60
void sub_000000014101D780(const PointGrid_14102AF00* pGrid, const Vector3_140932EE0* pPosition, float fRadius, D2RecordStrc* pSink);   // 0x000000014101D780
void sub_0000000140805540(unsigned int* pValues, unsigned int nValue, unsigned int nCount);   // 0x0000000140805540

inline Index_14101AAC0 FindId_14101AAC0(const Table_14101AAC0* pTable, Id_14101AAC0 nId)
{
    if (nId.nValue)
    {
        for (unsigned int i = 0; i < pTable->nCount; ++i)
        {
            if (nId.nValue == pTable->pEntries[i].nId.nValue)
                return Index_14101AAC0{(int)i};
        }
    }
    return (*(Index_14101AAC0*)&g_0000000141D38140);
}

// Finds the nearest point of the sampler's shape for each position, within that position's radius, and writes its
// first value; fills the output with infinity when there is no such shape.
// 0x000000014101AAC0
void sub_000000014101AAC0(Span_14101AAC0<Value_14101AAC0>* pOut, const Samplers_14101AAC0* pSamplers, const Span_14101AAC0<const Vector3_140932EE0>* pPositions, const Span_14101AAC0<const float>* pRadii, unsigned int nSampler)
{
    if (nSampler >= pSamplers->nCount)
        return;
    Id_14101AAC0 nId = pSamplers->pIds[nSampler];
    if (pSamplers->pLayer && pSamplers->pUnknown08)
    {
        const Descriptor_14101AAC0* pDescriptor = pSamplers->pLayer->pDescriptor;
        if (pDescriptor && (*(int*)&g_0000000141EBB498) == pDescriptor->pClass->nId)
        {
            const PointGrid_14102AF00* pShape = pDescriptor->pShape;
            if (pShape)
            {
                void* pTransforms = pDescriptor->pResource->GetTransforms();
                Index_14101AAC0 nIndex = FindId_14101AAC0(pDescriptor->pResource->GetTable(), nId);
                if (nIndex.nValue != (*(Index_14101AAC0*)&g_0000000141D38140).nValue)
                {
                    Value_14101AAC0* pTo = pOut->pData;
                    Value_14101AAC0* const pEnd = pOut->End();
                    const Vector3_140932EE0* pFrom = pPositions->pData;
                    const float* pRadius = pRadii->pData;
                    D2RecordStrc tNearest(pShape, pTransforms, nIndex.nValue);
                    while (pTo < pEnd)
                    {
                        sub_000000014101CF60((Shape_14101CF60*)&tNearest, *pRadius);
                        sub_000000014101D780(pShape, pFrom, *pRadius, &tNearest);
                        *pTo = tNearest.vA;
                        ++pTo;
                        pFrom = Advance_14101AAC0(pFrom, pPositions->nStride);
                        pRadius = Advance_14101AAC0(pRadius, pRadii->nStride);
                    }
                    return;
                }
            }
        }
    }
    sub_0000000140805540((unsigned int*)pOut->pData, 0x7F800000, pOut->GetSize() / 4);
}
