struct Index_14102D200 { int nValue; };
extern int g_0000000141D38140;   // 0x0000000141D38140
struct Id_141028590 { int nValue; };
struct sub_0000000140F0CDA0_Value;
extern sub_0000000140F0CDA0_Value g_0000000141EBB498;   // 0x0000000141EBB498

struct Vector3_140932EE0
{
    float aValues[3];
};
struct Vec_14102D200
{
    int a[4];

    Vec_14102D200() {}
    explicit Vec_14102D200(int n) { a[0] = n; a[1] = n; a[2] = n; a[3] = n; }
};
// A row of values nStride bytes apart.
template <class T> struct Span_141028590
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    T* End() const { return (T*)((char*)pData + (nStride ? nStride * nCount : (unsigned int)sizeof(T))); }
};
template <class T> inline T* Advance_141028590(T* p, unsigned int nStride) { return (T*)((char*)p + nStride); }

struct Entry_141028590
{
    char unk0x00[8];
    Id_141028590 nId;                           // 0x08
};
struct Table_141028590
{
    Entry_141028590* pEntries;                  // 0x00
    unsigned int nCount;                    // 0x08
};
struct PointGrid_14102AF00;
struct Handles_14102D200;
struct Storages_14102D200;
struct Resource_141028590
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual const Table_141028590* GetTable();      // 0x18
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void* GetTransforms();          // 0x58
};
struct Class_141028590
{
    char unk0x00[8];
    int nId;                                // 0x08
};
struct Descriptor_141028590
{
    void* pUnknown00;
    Class_141028590* pClass;                    // 0x08
    char unk0x10[0x10];
    const PointGrid_14102AF00* pGrid;            // 0x20
    Resource_141028590* pResource;              // 0x28
};
struct Layer_141028590
{
    char unk0x00[0x18];
    Descriptor_141028590* pDescriptor;          // 0x18
};
struct Samplers_141028590
{
    Layer_141028590* pLayer;                    // 0x00
    void* pUnknown08;                       // 0x08
    Id_141028590* pIds;                         // 0x10
    unsigned int nCount;                    // 0x18
};

// The search's running result, and the grid it searches.
struct Object_1410325A0
{
    float fRadiusSq;                        // 0x00
    Vec_14102D200 tSum;                     // 0x04
    Vec_14102D200 tMean;                    // 0x14
    float fCount;                           // 0x24
    const Handles_14102D200* pRefs;         // 0x28
    const Storages_14102D200* pSource;      // 0x30
    Index_14102D200 tStream;                // 0x38

    Object_1410325A0(const void* p, const void* q, Index_14102D200 n) : fRadiusSq(0), tSum(0), tMean(0), fCount(0), pRefs((const Handles_14102D200*)p), pSource((const Storages_14102D200*)q), tStream(n) {}
    void Reset(float f) { fRadiusSq = f; tSum = Vec_14102D200(0); fCount = 0; }
};
void sub_000000014102D200(const PointGrid_14102AF00* pGrid, const Vector3_140932EE0* pPosition, float fRadius, Object_1410325A0* pSink);   // 0x000000014102D200

inline Index_14102D200 FindId_141028590(const Table_141028590* pTable, Id_141028590 nId)
{
    if (nId.nValue)
    {
        for (unsigned int i = 0; i < pTable->nCount; ++i)
        {
            if (nId.nValue == pTable->pEntries[i].nId.nValue)
                return Index_14102D200{(int)i};
        }
    }
    return (*(Index_14102D200*)&g_0000000141D38140);
}

// Searches the sampler's point grid around each position, with that position's radius, and writes the second summed value of the points that lie within the position's radius;
// false when there is no such grid.
// 0x0000000141028590
bool sub_0000000141028590(Span_141028590<Vec_14102D200>* pOut, const Samplers_141028590* pSamplers, const Span_141028590<const Vector3_140932EE0>* pPositions, const Span_141028590<const float>* pRadii, Id_141028590 nId)
{
    if (!pSamplers || !pSamplers->pLayer || !pSamplers->pUnknown08)
        return false;
    const Descriptor_141028590* pDescriptor = pSamplers->pLayer->pDescriptor;
    if (!pDescriptor || (*(int*)&g_0000000141EBB498) != pDescriptor->pClass->nId)
        return false;
    const PointGrid_14102AF00* pGrid = pDescriptor->pGrid;
    if (!pGrid)
        return false;
    void* pTransforms = pDescriptor->pResource->GetTransforms();
    Index_14102D200 nIndex = FindId_141028590(pDescriptor->pResource->GetTable(), nId);
    if (nIndex.nValue == (*(Index_14102D200*)&g_0000000141D38140).nValue)
        return false;
    Vec_14102D200* pTo = pOut->pData;
    Vec_14102D200* const pEnd = pOut->End();
    const Vector3_140932EE0* pFrom = pPositions->pData;
    const float* pRadius = pRadii->pData;
    Object_1410325A0 tFound(pGrid, pTransforms, nIndex);
    while (pTo < pEnd)
    {
        tFound.Reset(*pRadius * *pRadius);
        sub_000000014102D200(pGrid, pFrom, *pRadius, &tFound);
        *pTo = tFound.tMean;
        ++pTo;
        pFrom = Advance_141028590(pFrom, pPositions->nStride);
        pRadius = Advance_141028590(pRadius, pRadii->nStride);
    }
    return true;
}
