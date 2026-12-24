namespace {
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct Scalar_140FA6060
{
    float fValue;

    Scalar_140FA6060() {}
    Scalar_140FA6060(float f) : fValue(f) {}
};

// What the spring pulls towards.
struct Target_140FA6060
{
    void* pObject;                          // 0x00

    void Clear() { memset(this, 0, sizeof(*this)); }
};

// A spring on one value: how hard it pulls, where to, and how.
struct Spring_140FA6060
{
    float fSquared;                         // 0x00
    float fInverse;                         // 0x04
    Scalar_140FA6060 tVelocity;                        // 0x08
    Target_140FA6060 tTarget;                          // 0x10
    char unk0x18[0x3C];
    int nMode;                              // 0x54

    void Reset(float fRate, int nNewMode);
};

// 0x0000000140FA6060
__declspec(noinline) void Spring_140FA6060::Reset(float fRate, int nNewMode)
{
    tTarget.Clear();
    fSquared = fRate * fRate;
    fInverse = 1.0f / fRate;
    tVelocity = Scalar_140FA6060(0.0f);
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
struct Index_140FA4CE0 { int nValue; };
extern int g_0000000141C48F60;   // 0x0000000141C48F60
struct Id_140FA4CE0 { int nValue; };
struct sub_0000000140E88A70_Value;
extern sub_0000000140E88A70_Value g_0000000141DCC0C4;   // 0x0000000141DCC0C4

struct Position_140FA4CE0
{
    float x, y, z;
};
// A row of values nStride bytes apart.
template <class T> struct Span_140FA4CE0
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    T* End() const { return (T*)((char*)pData + (nStride ? nStride * nCount : (unsigned int)sizeof(T))); }
};
template <class T> inline T* Advance_140FA4CE0(T* p, unsigned int nStride) { return (T*)((char*)p + nStride); }

struct Entry_140FA4CE0
{
    char unk0x00[8];
    Id_140FA4CE0 nId;                           // 0x08
};
struct Table_140FA4CE0
{
    Entry_140FA4CE0* pEntries;                  // 0x00
    unsigned int nCount;                    // 0x08
};
struct Shape_140FA4CE0;
struct Resource_140FA4CE0
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual const Table_140FA4CE0* GetTable();      // 0x18
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void* GetTransforms();          // 0x58
};
struct Class_140FA4CE0
{
    char unk0x00[8];
    int nId;                                // 0x08
};
struct Descriptor_140FA4CE0
{
    void* pUnknown00;
    Class_140FA4CE0* pClass;                    // 0x08
    char unk0x10[0x10];
    const Shape_140FA4CE0* pShape;              // 0x20
    Resource_140FA4CE0* pResource;              // 0x28
};
struct Layer_140FA4CE0
{
    char unk0x00[0x18];
    Descriptor_140FA4CE0* pDescriptor;          // 0x18
};
struct Samplers_140FA4CE0
{
    Layer_140FA4CE0* pLayer;                    // 0x00
    void* pUnknown08;                       // 0x08
    Id_140FA4CE0* pIds;                         // 0x10
    unsigned int nCount;                    // 0x18
};

struct Value_140FA4CE0
{
    float x;

    Value_140FA4CE0();   // 0x00000001402DCFB0
};

struct Ids_140FA4CE0
{
    char unk0x00[0x18];
    const int* pValues;                     // 0x18
};
struct Weights_140FA4CE0;
struct Other_140FA4CE0;

// The nearest points of a shape found so far, and the shape they are on.
struct Nearest_140FA4CE0
{
    float fRadiusSquared;                   // 0x00
    float fInverseRadius;                   // 0x04
    float aFirst[1];                       // 0x08
    float aSecond[1];                      // 0x0C
    char unk0x10[0x40];
    void* pUnknown;                         // 0x50: aligns the whole

    __forceinline Nearest_140FA4CE0(const Shape_140FA4CE0* pShape, const Weights_140FA4CE0* pWeights, const Other_140FA4CE0* pOther, void* pTransforms, Index_140FA4CE0 nIndex, Value_140FA4CE0* pValues, int* pCounts)
    {
        new (this, Here()) Node_140F98C40((void*)pShape, (void*)pWeights, (void*)pOther, pTransforms, nIndex.nValue, pValues, pCounts);
    }
    __forceinline void Reset(float fRadius, int nId) { ((Spring_140FA6060*)this)->Reset(fRadius, nId); }
};
void sub_0000000140FAB870(const Shape_140FA4CE0* pShape, const Position_140FA4CE0* pPoint, float fRadius, Nearest_140FA4CE0* pNearest);   // 0x0000000140FAB870

inline Index_140FA4CE0 FindId_140FA4CE0(const Table_140FA4CE0* pTable, Id_140FA4CE0 nId)
{
    if (nId.nValue)
    {
        for (unsigned int i = 0; i < pTable->nCount; ++i)
        {
            if (nId.nValue == pTable->pEntries[i].nId.nValue)
                return Index_140FA4CE0{(int)i};
        }
    }
    return (*(Index_140FA4CE0*)&g_0000000141C48F60);
}

template <class T> struct W_140FA4CE0 { T v; };
// 0x0000000140FA4CE0
bool sub_0000000140FA4CE0(Span_140FA4CE0<Value_140FA4CE0>* pOut, const Samplers_140FA4CE0* pSamplers, const Span_140FA4CE0<const Position_140FA4CE0>* pPositions, const Span_140FA4CE0<const float>* pRadii, const Weights_140FA4CE0* pWeights, Id_140FA4CE0 nId, const Ids_140FA4CE0* pIds, const Other_140FA4CE0* pOther, bool bSecond)
{
    if (!pSamplers || !pSamplers->pLayer || !pSamplers->pUnknown08)
        return false;
    const Descriptor_140FA4CE0* pDescriptor = pSamplers->pLayer->pDescriptor;
    if (!pDescriptor || (*(int*)&g_0000000141DCC0C4) != pDescriptor->pClass->nId)
        return false;
    const Shape_140FA4CE0* pShape = pDescriptor->pShape;
    if (!pShape)
        return false;
    void* pTransforms = pDescriptor->pResource->GetTransforms();
    Index_140FA4CE0 nIndex = FindId_140FA4CE0(pDescriptor->pResource->GetTable(), nId);
    if (nIndex.nValue == (*(Index_140FA4CE0*)&g_0000000141C48F60).nValue)
        return false;
    Value_140FA4CE0 aValues[64];
    int aCounts[64];
    Value_140FA4CE0* pTo = pOut->pData;
    Value_140FA4CE0* const pEnd = pOut->End();
    const Position_140FA4CE0* pFrom = pPositions->pData;
    const float* pRadius = pRadii->pData;
    W_140FA4CE0<const int*> pId = {[&] { return pIds; }()->pValues};
    Nearest_140FA4CE0 tNearest(pShape, pWeights, pOther, pTransforms, nIndex, aValues, aCounts);
    while (pTo < pEnd)
    {
        tNearest.Reset(*pRadius, *pId.v);
        sub_0000000140FAB870(pShape, pFrom, *pRadius, &tNearest);
        *pTo = *(const Value_140FA4CE0*)(bSecond ? tNearest.aSecond : tNearest.aFirst);
        ++pTo;
        pFrom = Advance_140FA4CE0(pFrom, pPositions->nStride);
        pRadius = Advance_140FA4CE0(pRadius, pRadii->nStride);
        ++pId.v;
    }
    return true;
}
