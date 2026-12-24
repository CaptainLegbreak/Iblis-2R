struct Index_140F967F0 { int nValue; };
extern int g_0000000141C48F60;   // 0x0000000141C48F60
struct Id_140F967F0 { int nValue; };
struct sub_0000000140E88A70_Value;
extern sub_0000000140E88A70_Value g_0000000141DCC0C4;   // 0x0000000141DCC0C4

struct Vector3_1408C1670
{
    float x, y, z;
};
struct Value_140F967F0
{
    float a[3];

    Value_140F967F0() {}
    explicit Value_140F967F0(float n) { a[0] = n; a[1] = n; a[2] = n; }
};
// A row of values nStride bytes apart.
template <class T> struct Span_140F967F0
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    unsigned int GetSize() const { return nStride ? nStride * nCount : (unsigned int)sizeof(T); }
    T* End() const { return (T*)((char*)pData + GetSize()); }
};
template <class T> inline T* Advance_140F967F0(T* p, unsigned int nStride) { return (T*)((char*)p + nStride); }

struct Entry_140F967F0
{
    char unk0x00[8];
    Id_140F967F0 nId;                           // 0x08
};
struct Table_140F967F0
{
    Entry_140F967F0* pEntries;                  // 0x00
    unsigned int nCount;                    // 0x08
};
struct PointGrid_140FA6C30;
struct Resource_140F967F0
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual const Table_140F967F0* GetTable();      // 0x18
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void* GetTransforms();          // 0x58
};
struct Class_140F967F0
{
    char unk0x00[8];
    int nId;                                // 0x08
};
struct Descriptor_140F967F0
{
    void* pUnknown00;
    Class_140F967F0* pClass;                    // 0x08
    char unk0x10[0x10];
    const PointGrid_140FA6C30* pShape;              // 0x20
    Resource_140F967F0* pResource;              // 0x28
};
struct Layer_140F967F0
{
    char unk0x00[0x18];
    Descriptor_140F967F0* pDescriptor;          // 0x18
};
struct Samplers_140F967F0
{
    Layer_140F967F0* pLayer;                    // 0x00
    void* pUnknown08;                       // 0x08
    Id_140F967F0* pIds;                         // 0x10
    unsigned int nCount;                    // 0x18
};

struct D2RecordStrc
{
    float fDistanceSquared;                 // 0x00
    Value_140F967F0 vA;                     // 0x04
    int nC;                                 // 0x10
    const PointGrid_140FA6C30* pShape;      // 0x18
    void* pTransforms;                      // 0x20
    int nIndex;                             // 0x28

    D2RecordStrc(const PointGrid_140FA6C30* pFirst, void* pSecond, int nValue);   // 0x0000000140F98CD0
};
struct Shape_140F98C90;
void sub_0000000140F98C90(Shape_140F98C90* pShape, float fRadius);   // 0x0000000140F98C90
void sub_0000000140F994B0(const PointGrid_140FA6C30* pGrid, const Vector3_1408C1670* pPosition, float fRadius, D2RecordStrc* pSink);   // 0x0000000140F994B0
void sub_0000000140794420(unsigned int* pValues, unsigned int nValue, unsigned int nCount);   // 0x0000000140794420

inline Index_140F967F0 FindId_140F967F0(const Table_140F967F0* pTable, Id_140F967F0 nId)
{
    if (nId.nValue)
    {
        for (unsigned int i = 0; i < pTable->nCount; ++i)
        {
            if (nId.nValue == pTable->pEntries[i].nId.nValue)
                return Index_140F967F0{(int)i};
        }
    }
    return (*(Index_140F967F0*)&g_0000000141C48F60);
}

// Finds the nearest point of the sampler's shape for each position, within that position's radius, and writes its
// first value; fills the output with infinity when there is no such shape.
// 0x0000000140F967F0
void sub_0000000140F967F0(Span_140F967F0<Value_140F967F0>* pOut, const Samplers_140F967F0* pSamplers, const Span_140F967F0<const Vector3_1408C1670>* pPositions, const Span_140F967F0<const float>* pRadii, unsigned int nSampler)
{
    if (nSampler >= pSamplers->nCount)
        return;
    Id_140F967F0 nId = pSamplers->pIds[nSampler];
    if (pSamplers->pLayer && pSamplers->pUnknown08)
    {
        const Descriptor_140F967F0* pDescriptor = pSamplers->pLayer->pDescriptor;
        if (pDescriptor && (*(int*)&g_0000000141DCC0C4) == pDescriptor->pClass->nId)
        {
            const PointGrid_140FA6C30* pShape = pDescriptor->pShape;
            if (pShape)
            {
                void* pTransforms = pDescriptor->pResource->GetTransforms();
                Index_140F967F0 nIndex = FindId_140F967F0(pDescriptor->pResource->GetTable(), nId);
                if (nIndex.nValue != (*(Index_140F967F0*)&g_0000000141C48F60).nValue)
                {
                    Value_140F967F0* pTo = pOut->pData;
                    Value_140F967F0* const pEnd = pOut->End();
                    const Vector3_1408C1670* pFrom = pPositions->pData;
                    const float* pRadius = pRadii->pData;
                    D2RecordStrc tNearest(pShape, pTransforms, nIndex.nValue);
                    while (pTo < pEnd)
                    {
                        sub_0000000140F98C90((Shape_140F98C90*)&tNearest, *pRadius);
                        sub_0000000140F994B0(pShape, pFrom, *pRadius, &tNearest);
                        *pTo = tNearest.vA;
                        ++pTo;
                        pFrom = Advance_140F967F0(pFrom, pPositions->nStride);
                        pRadius = Advance_140F967F0(pRadius, pRadii->nStride);
                    }
                    return;
                }
            }
        }
    }
    sub_0000000140794420((unsigned int*)pOut->pData, 0x7F800000, pOut->GetSize() / 4);
}
