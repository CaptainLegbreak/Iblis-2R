namespace {
struct Vec3_140F98BF0
{
    float x, y, z;

    Vec3_140F98BF0() {}
    Vec3_140F98BF0(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
};

// A spring on a vector: how hard it pulls, where to, and how.
struct Spring_140F98BF0
{
    float fSquared;                         // 0x00
    float fInverse;                         // 0x04
    Vec3_140F98BF0 tVelocity;               // 0x08
    int nState;                              // 0x14
    char unk0x18[0x3C];
    int nMode;                              // 0x54

    void Reset(float fRate, int nNewMode);
};

// 0x0000000140F98BF0
__declspec(noinline) void Spring_140F98BF0::Reset(float fRate, int nNewMode)
{
    fSquared = fRate * fRate;
    fInverse = 1.0f / fRate;
    tVelocity = Vec3_140F98BF0(0.0f, 0.0f, 0.0f);
    nState = 0;
    nMode = nNewMode;
}
}
namespace {
struct Node_140F98C40
{
    void* p00;
    void* p08;
    void* p10;
    void* p18;
    void* p20;
    void* p28;
    void* p30;
    int n38;
    void* p40;
    void* p48;
    int n50;
    int n54;

    Node_140F98C40(void* pA, void* pB, void* pC, void* pD, int nE, void* pF, void* pG);
};

// 0x0000000140F98C40
__declspec(noinline) Node_140F98C40::Node_140F98C40(void* pA, void* pB, void* pC, void* pD, int nE, void* pF, void* pG)
    : p00(nullptr), p08(nullptr), p10(nullptr), p18(pA), p20(pB), p28(pC), p30(pD), n38(nE), p40(pF), p48(pG), n50(0), n54(-1)
{
}
struct Here {};
__forceinline void* operator_new_dummy() { return 0; }
}
__forceinline void* operator new(unsigned long long, void* p, Here) noexcept { return p; }
__forceinline void operator delete(void*, void*, Here) noexcept {}
struct Index_140F965F0 { int nValue; };
extern int g_0000000141C48F60;   // 0x0000000141C48F60
struct Id_140F965F0 { int nValue; };
struct sub_0000000140E88A70_Value;
extern sub_0000000140E88A70_Value g_0000000141DCC0C4;   // 0x0000000141DCC0C4

struct Vector3_1408C1670
{
    float x, y, z;
};
// A row of values nStride bytes apart.
template <class T> struct Span_140F965F0
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    T* End() const { return (T*)((char*)pData + (nStride ? nStride * nCount : (unsigned int)sizeof(T))); }
};
template <class T> inline T* Advance_140F965F0(T* p, unsigned int nStride) { return (T*)((char*)p + nStride); }

struct Entry_140F965F0
{
    char unk0x00[8];
    Id_140F965F0 nId;                           // 0x08
};
struct Table_140F965F0
{
    Entry_140F965F0* pEntries;                  // 0x00
    unsigned int nCount;                    // 0x08
};
struct PointGrid_140FA6C30;
struct Resource_140F965F0
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual const Table_140F965F0* GetTable();      // 0x18
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void* GetTransforms();          // 0x58
};
struct Class_140F965F0
{
    char unk0x00[8];
    int nId;                                // 0x08
};
struct Descriptor_140F965F0
{
    void* pUnknown00;
    Class_140F965F0* pClass;                    // 0x08
    char unk0x10[0x10];
    const PointGrid_140FA6C30* pShape;              // 0x20
    Resource_140F965F0* pResource;              // 0x28
};
struct Layer_140F965F0
{
    char unk0x00[0x18];
    Descriptor_140F965F0* pDescriptor;          // 0x18
};
struct Samplers_140F965F0
{
    Layer_140F965F0* pLayer;                    // 0x00
    void* pUnknown08;                       // 0x08
    Id_140F965F0* pIds;                         // 0x10
    unsigned int nCount;                    // 0x18
};

struct Value_140F965F0
{
    float x, y, z;

    Value_140F965F0();   // 0x00000001402DCFB0
};

struct Ids_140F965F0
{
    char unk0x00[0x18];
    const int* pValues;                     // 0x18
};
struct Weights_140F965F0;
struct Other_140F965F0;

// The nearest points of a shape found so far, and the shape they are on.
struct Directions_140F999B0
{
    float fRadiusSquared;                   // 0x00
    float fInverseRadius;                   // 0x04
    float aFirst[3];                       // 0x08
    float aSecond[3];                      // 0x14
    char unk0x20[0x30];
    void* pUnknown;                         // 0x50: aligns the whole

    __forceinline Directions_140F999B0(const PointGrid_140FA6C30* pShape, const Weights_140F965F0* pWeights, const Other_140F965F0* pOther, void* pTransforms, Index_140F965F0 nIndex, Value_140F965F0* pValues, int* pCounts)
    {
        new (this, Here()) Node_140F98C40((void*)pShape, (void*)pWeights, (void*)pOther, pTransforms, nIndex.nValue, pValues, pCounts);
    }
    __forceinline void Reset(float fRadius, int nId) { ((Spring_140F98BF0*)this)->Reset(fRadius, nId); }
};
void sub_0000000140F999B0(const PointGrid_140FA6C30* pGrid, const Vector3_1408C1670* pPosition, float fRadius, Directions_140F999B0* pSink);   // 0x0000000140F999B0

inline Index_140F965F0 FindId_140F965F0(const Table_140F965F0* pTable, Id_140F965F0 nId)
{
    if (nId.nValue)
    {
        for (unsigned int i = 0; i < pTable->nCount; ++i)
        {
            if (nId.nValue == pTable->pEntries[i].nId.nValue)
                return Index_140F965F0{(int)i};
        }
    }
    return (*(Index_140F965F0*)&g_0000000141C48F60);
}

template <class T> struct W_140F965F0 { T v; };
// 0x0000000140F965F0
bool sub_0000000140F965F0(Span_140F965F0<Value_140F965F0>* pOut, const Samplers_140F965F0* pSamplers, const Span_140F965F0<const Vector3_1408C1670>* pPositions, const Span_140F965F0<const float>* pRadii, const Weights_140F965F0* pWeights, Id_140F965F0 nId, const Ids_140F965F0* pIds, const Other_140F965F0* pOther)
{
    if (!pSamplers || !pSamplers->pLayer || !pSamplers->pUnknown08)
        return false;
    const Descriptor_140F965F0* pDescriptor = pSamplers->pLayer->pDescriptor;
    if (!pDescriptor || (*(int*)&g_0000000141DCC0C4) != pDescriptor->pClass->nId)
        return false;
    const PointGrid_140FA6C30* pShape = pDescriptor->pShape;
    if (!pShape)
        return false;
    void* pTransforms = pDescriptor->pResource->GetTransforms();
    Index_140F965F0 nIndex = FindId_140F965F0(pDescriptor->pResource->GetTable(), nId);
    if (nIndex.nValue == (*(Index_140F965F0*)&g_0000000141C48F60).nValue)
        return false;
    Value_140F965F0 aValues[64];
    int aCounts[64];
    Value_140F965F0* pTo = pOut->pData;
    Value_140F965F0* const pEnd = pOut->End();
    const Vector3_1408C1670* pFrom = pPositions->pData;
    const float* pRadius = pRadii->pData;
    W_140F965F0<const int*> pId = {[&] { return pIds; }()->pValues};
    Directions_140F999B0 tNearest(pShape, pWeights, pOther, pTransforms, nIndex, aValues, aCounts);
    while (pTo < pEnd)
    {
        tNearest.Reset(*pRadius, *pId.v);
        sub_0000000140F999B0(pShape, pFrom, *pRadius, &tNearest);
        *pTo = *(const Value_140F965F0*)tNearest.aFirst;
        ++pTo;
        pFrom = Advance_140F965F0(pFrom, pPositions->nStride);
        pRadius = Advance_140F965F0(pRadius, pRadii->nStride);
        ++pId.v;
    }
    return true;
}
