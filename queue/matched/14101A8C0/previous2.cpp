namespace {
struct Vec3_14101CEC0
{
    float x, y, z;

    Vec3_14101CEC0() {}
    Vec3_14101CEC0(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
};

// A spring on a vector: how hard it pulls, where to, and how.
struct Spring_14101CEC0
{
    float fSquared;                         // 0x00
    float fInverse;                         // 0x04
    Vec3_14101CEC0 tVelocity;               // 0x08
    int nState;                              // 0x14
    char unk0x18[0x3C];
    int nMode;                              // 0x54

    void Reset(float fRate, int nNewMode);
};

// 0x000000014101CEC0
__declspec(noinline) void Spring_14101CEC0::Reset(float fRate, int nNewMode)
{
    fSquared = fRate * fRate;
    fInverse = 1.0f / fRate;
    tVelocity = Vec3_14101CEC0(0.0f, 0.0f, 0.0f);
    nState = 0;
    nMode = nNewMode;
}
}
namespace {
struct Node_14101CF10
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

    Node_14101CF10(void* pA, void* pB, void* pC, void* pD, int nE, void* pF, void* pG);
};

// 0x000000014101CF10
__declspec(noinline) Node_14101CF10::Node_14101CF10(void* pA, void* pB, void* pC, void* pD, int nE, void* pF, void* pG)
    : p00(nullptr), p08(nullptr), p10(nullptr), p18(pA), p20(pB), p28(pC), p30(pD), n38(nE), p40(pF), p48(pG), n50(0), n54(-1)
{
}
struct Here {};
__forceinline void* operator_new_dummy() { return 0; }
}
__forceinline void* operator new(unsigned long long, void* p, Here) noexcept { return p; }
__forceinline void operator delete(void*, void*, Here) noexcept {}
struct Index_14101A8C0 { int nValue; };
extern int g_0000000141D38140;   // 0x0000000141D38140
// iblis: differs the "not found" index is an index object, not a plain int
struct Id_14101A8C0 { int nValue; };
struct sub_0000000140F0CDA0_Value;
extern sub_0000000140F0CDA0_Value g_0000000141EBB498;   // 0x0000000141EBB498
// iblis: differs only the 32-bit id is read here

struct Position_14101A8C0
{
    float x, y, z;
};
// A row of values nStride bytes apart.
template <class T> struct Span_14101A8C0
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    T* End() const { return (T*)((char*)pData + (nStride ? nStride * nCount : (unsigned int)sizeof(T))); }
};
template <class T> inline T* Advance_14101A8C0(T* p, unsigned int nStride) { return (T*)((char*)p + nStride); }

struct Entry_14101A8C0
{
    char unk0x00[8];
    Id_14101A8C0 nId;                           // 0x08
};
struct Table_14101A8C0
{
    Entry_14101A8C0* pEntries;                  // 0x00
    unsigned int nCount;                    // 0x08
};
struct Shape_14101A8C0;
struct Resource_14101A8C0
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual const Table_14101A8C0* GetTable();      // 0x18
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void* GetTransforms();          // 0x58
};
struct Class_14101A8C0
{
    char unk0x00[8];
    int nId;                                // 0x08
};
struct Descriptor_14101A8C0
{
    void* pUnknown00;
    Class_14101A8C0* pClass;                    // 0x08
    char unk0x10[0x10];
    const Shape_14101A8C0* pShape;              // 0x20
    Resource_14101A8C0* pResource;              // 0x28
};
struct Layer_14101A8C0
{
    char unk0x00[0x18];
    Descriptor_14101A8C0* pDescriptor;          // 0x18
};
struct Samplers_14101A8C0
{
    Layer_14101A8C0* pLayer;                    // 0x00
    void* pUnknown08;                       // 0x08
    Id_14101A8C0* pIds;                         // 0x10
    unsigned int nCount;                    // 0x18
};

struct Value_14101A8C0
{
    float x, y, z;

    Value_14101A8C0();   // 0x00000001403264A0
};

struct Ids_14101A8C0
{
    char unk0x00[0x18];
    const int* pValues;                     // 0x18
};
struct Weights_14101A8C0;
struct Other_14101A8C0;

// The nearest points of a shape found so far, and the shape they are on.
struct Nearest_14101A8C0
{
    float fRadiusSquared;                   // 0x00
    float fInverseRadius;                   // 0x04
    float aFirst[3];                       // 0x08
    float aSecond[3];                      // 0x14
    char unk0x20[0x30];
    void* pUnknown;                         // 0x50: aligns the whole

    __forceinline Nearest_14101A8C0(const Shape_14101A8C0* pShape, const Weights_14101A8C0* pWeights, const Other_14101A8C0* pOther, void* pTransforms, Index_14101A8C0 nIndex, Value_14101A8C0* pValues, int* pCounts)
    {
        new (this, Here()) Node_14101CF10((void*)pShape, (void*)pWeights, (void*)pOther, pTransforms, nIndex.nValue, pValues, pCounts);
    }
    __forceinline void Reset(float fRadius, int nId) { ((Spring_14101CEC0*)this)->Reset(fRadius, nId); }
};
void sub_000000014101DC80(const Shape_14101A8C0* pShape, const Position_14101A8C0* pPoint, float fRadius, Nearest_14101A8C0* pNearest);   // 0x000000014101DC80

inline Index_14101A8C0 FindId_14101A8C0(const Table_14101A8C0* pTable, Id_14101A8C0 nId)
{
    if (nId.nValue)
    {
        for (unsigned int i = 0; i < pTable->nCount; ++i)
        {
            if (nId.nValue == pTable->pEntries[i].nId.nValue)
                return Index_14101A8C0{(int)i};
        }
    }
    return (*(Index_14101A8C0*)&g_0000000141D38140);
}

template <class T> struct W_14101A8C0 { T v; };
// 0x000000014101A8C0
bool sub_000000014101A8C0(Span_14101A8C0<Value_14101A8C0>* pOut, const Samplers_14101A8C0* pSamplers, const Span_14101A8C0<const Position_14101A8C0>* pPositions, const Span_14101A8C0<const float>* pRadii, const Weights_14101A8C0* pWeights, Id_14101A8C0 nId, const Ids_14101A8C0* pIds, const Other_14101A8C0* pOther)
{
    if (!pSamplers || !pSamplers->pLayer || !pSamplers->pUnknown08)
        return false;
    const Descriptor_14101A8C0* pDescriptor = pSamplers->pLayer->pDescriptor;
    if (!pDescriptor || (*(int*)&g_0000000141EBB498) != pDescriptor->pClass->nId)
        return false;
    const Shape_14101A8C0* pShape = pDescriptor->pShape;
    if (!pShape)
        return false;
    void* pTransforms = pDescriptor->pResource->GetTransforms();
    Index_14101A8C0 nIndex = FindId_14101A8C0(pDescriptor->pResource->GetTable(), nId);
    if (nIndex.nValue == (*(Index_14101A8C0*)&g_0000000141D38140).nValue)
        return false;
    Value_14101A8C0 aValues[64];
    int aCounts[64];
    Value_14101A8C0* pTo = pOut->pData;
    Value_14101A8C0* const pEnd = pOut->End();
    const Position_14101A8C0* pFrom = pPositions->pData;
    const float* pRadius = pRadii->pData;
    W_14101A8C0<const int*> pId = {[&] { return pIds; }()->pValues};
    Nearest_14101A8C0 tNearest(pShape, pWeights, pOther, pTransforms, nIndex, aValues, aCounts);
    while (pTo < pEnd)
    {
        tNearest.Reset(*pRadius, *pId.v);
        sub_000000014101DC80(pShape, pFrom, *pRadius, &tNearest);
        *pTo = *(const Value_14101A8C0*)tNearest.aFirst;
        ++pTo;
        pFrom = Advance_14101A8C0(pFrom, pPositions->nStride);
        pRadius = Advance_14101A8C0(pRadius, pRadii->nStride);
        ++pId.v;
    }
    return true;
}
