struct Index_140FA8F30 { int nValue; };
extern int g_0000000141C48F60;   // 0x0000000141C48F60
struct Id_140FA42C0 { int nValue; };
struct sub_0000000140E88A70_Value;
extern sub_0000000140E88A70_Value g_0000000141DCC0C4;   // 0x0000000141DCC0C4

struct Vector3_1408C1670
{
    float aValues[3];
};
struct Vec_140FA8F30
{
    int a[4];

    Vec_140FA8F30() {}
    explicit Vec_140FA8F30(int n) { a[0] = n; a[1] = n; a[2] = n; a[3] = n; }
};
// A row of values nStride bytes apart.
template <class T> struct Span_140FA42C0
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    T* End() const { return (T*)((char*)pData + (nStride ? nStride * nCount : (unsigned int)sizeof(T))); }
};
template <class T> inline T* Advance_140FA42C0(T* p, unsigned int nStride) { return (T*)((char*)p + nStride); }

struct Entry_140FA42C0
{
    char unk0x00[8];
    Id_140FA42C0 nId;                           // 0x08
};
struct Table_140FA42C0
{
    Entry_140FA42C0* pEntries;                  // 0x00
    unsigned int nCount;                    // 0x08
};
struct PointGrid_140FA6C30;
struct Handles_140FA8F30;
struct Storages_140FA8F30;
struct Resource_140FA42C0
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual const Table_140FA42C0* GetTable();      // 0x18
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void* GetTransforms();          // 0x58
};
struct Class_140FA42C0
{
    char unk0x00[8];
    int nId;                                // 0x08
};
struct Descriptor_140FA42C0
{
    void* pUnknown00;
    Class_140FA42C0* pClass;                    // 0x08
    char unk0x10[0x10];
    const PointGrid_140FA6C30* pGrid;            // 0x20
    Resource_140FA42C0* pResource;              // 0x28
};
struct Layer_140FA42C0
{
    char unk0x00[0x18];
    Descriptor_140FA42C0* pDescriptor;          // 0x18
};
struct Samplers_140FA42C0
{
    Layer_140FA42C0* pLayer;                    // 0x00
    void* pUnknown08;                       // 0x08
    Id_140FA42C0* pIds;                         // 0x10
    unsigned int nCount;                    // 0x18
};

// The search's running result, and the grid it searches.
struct Object_140FAE2D0
{
    float fRadiusSq;                        // 0x00
    Vec_140FA8F30 tSum;                     // 0x04
    Vec_140FA8F30 tMean;                    // 0x14
    float fCount;                           // 0x24
    const Handles_140FA8F30* pRefs;         // 0x28
    const Storages_140FA8F30* pSource;      // 0x30
    Index_140FA8F30 tStream;                // 0x38

    Object_140FAE2D0(const void* p, const void* q, Index_140FA8F30 n) : fRadiusSq(0), tSum(0), tMean(0), fCount(0), pRefs((const Handles_140FA8F30*)p), pSource((const Storages_140FA8F30*)q), tStream(n) {}
    void Reset(float f) { fRadiusSq = f; tSum = Vec_140FA8F30(0); fCount = 0; }
};
void sub_0000000140FA8F30(const PointGrid_140FA6C30* pGrid, const Vector3_1408C1670* pPosition, float fRadius, Object_140FAE2D0* pSink);   // 0x0000000140FA8F30

inline Index_140FA8F30 FindId_140FA42C0(const Table_140FA42C0* pTable, Id_140FA42C0 nId)
{
    if (nId.nValue)
    {
        for (unsigned int i = 0; i < pTable->nCount; ++i)
        {
            if (nId.nValue == pTable->pEntries[i].nId.nValue)
                return Index_140FA8F30{(int)i};
        }
    }
    return (*(Index_140FA8F30*)&g_0000000141C48F60);
}

// Searches the sampler's point grid around each position, with that position's radius, and writes the second summed value of the points that lie within the position's radius;
// false when there is no such grid.
// 0x0000000140FA42C0
bool sub_0000000140FA42C0(Span_140FA42C0<Vec_140FA8F30>* pOut, const Samplers_140FA42C0* pSamplers, const Span_140FA42C0<const Vector3_1408C1670>* pPositions, const Span_140FA42C0<const float>* pRadii, Id_140FA42C0 nId)
{
    if (!pSamplers || !pSamplers->pLayer || !pSamplers->pUnknown08)
        return false;
    const Descriptor_140FA42C0* pDescriptor = pSamplers->pLayer->pDescriptor;
    if (!pDescriptor || (*(int*)&g_0000000141DCC0C4) != pDescriptor->pClass->nId)
        return false;
    const PointGrid_140FA6C30* pGrid = pDescriptor->pGrid;
    if (!pGrid)
        return false;
    void* pTransforms = pDescriptor->pResource->GetTransforms();
    Index_140FA8F30 nIndex = FindId_140FA42C0(pDescriptor->pResource->GetTable(), nId);
    if (nIndex.nValue == (*(Index_140FA8F30*)&g_0000000141C48F60).nValue)
        return false;
    Vec_140FA8F30* pTo = pOut->pData;
    Vec_140FA8F30* const pEnd = pOut->End();
    const Vector3_1408C1670* pFrom = pPositions->pData;
    const float* pRadius = pRadii->pData;
    Object_140FAE2D0 tFound(pGrid, pTransforms, nIndex);
    while (pTo < pEnd)
    {
        tFound.Reset(*pRadius * *pRadius);
        sub_0000000140FA8F30(pGrid, pFrom, *pRadius, &tFound);
        *pTo = tFound.tMean;
        ++pTo;
        pFrom = Advance_140FA42C0(pFrom, pPositions->nStride);
        pRadius = Advance_140FA42C0(pRadius, pRadii->nStride);
    }
    return true;
}
