namespace {
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct Vec3_140FA5FB0
{
    float x, y, z;

    Vec3_140FA5FB0() {}
    Vec3_140FA5FB0(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
};

// What the spring pulls towards.
struct Target_140FA5FB0
{
    void* pObject;                          // 0x00

    void Clear() { memset(this, 0, sizeof(*this)); }
};

// A spring on a vector: how hard it pulls, where to, and how.
struct Spring_140FA5FB0
{
    float fSquared;                         // 0x00
    float fInverse;                         // 0x04
    Vec3_140FA5FB0 tVelocity;               // 0x08
    char unk0x14[0xC];
    Target_140FA5FB0 tTarget;                          // 0x20
    char unk0x28[0x3C];
    int nMode;                              // 0x64

    void Reset(float fRate, int nNewMode);
};

// 0x0000000140FA5FB0
__declspec(noinline) void Spring_140FA5FB0::Reset(float fRate, int nNewMode)
{
    fSquared = fRate * fRate;
    fInverse = 1.0f / fRate;
    tVelocity = Vec3_140FA5FB0(0.0f, 0.0f, 0.0f);
    nMode = nNewMode;
    tTarget.Clear();
}
}
namespace {
struct Record_140FA6000
{
    void* pUnused00;                // 0x00
    void* pUnused08;                // 0x08
    void* pUnused10;                // 0x10
    void* pUnused18;                // 0x18
    void* pUnused20;                // 0x20
    void* pFirst;                   // 0x28
    void* pSecond;                  // 0x30
    void* pThird;                   // 0x38
    void* pFourth;                  // 0x40
    int nValue;                     // 0x48
    void* pFifth;                   // 0x50
    void* pSixth;                   // 0x58
    int nState;                     // 0x60
    int nIndex;                     // 0x64

    Record_140FA6000(void* pFirstIn, void* pSecondIn, void* pThirdIn, void* pFourthIn, int nValueIn, void* pFifthIn,
                     void* pSixthIn);
};

// 0x0000000140FA6000
__declspec(noinline) Record_140FA6000::Record_140FA6000(void* pFirstIn, void* pSecondIn, void* pThirdIn, void* pFourthIn, int nValueIn,
                                   void* pFifthIn, void* pSixthIn)
    : pUnused00(nullptr), pUnused08(nullptr), pUnused10(nullptr), pUnused18(nullptr), pUnused20(nullptr),
      pFirst(pFirstIn), pSecond(pSecondIn), pThird(pThirdIn), pFourth(pFourthIn), nValue(nValueIn),
      pFifth(pFifthIn), pSixth(pSixthIn), nState(0), nIndex(-1)
{
}
struct Here {};
__forceinline void* operator_new_dummy() { return 0; }
}
__forceinline void* operator new(unsigned long long, void* p, Here) noexcept { return p; }
__forceinline void operator delete(void*, void*, Here) noexcept {}
struct Index_140FA5160 { int nValue; };
extern int g_0000000141C48F60;   // 0x0000000141C48F60
struct Id_140FA5160 { int nValue; };
struct sub_0000000140E88A70_Value;
extern sub_0000000140E88A70_Value g_0000000141DCC0C4;   // 0x0000000141DCC0C4

struct Vector3_1408C1670
{
    float x, y, z;
};
// A row of values nStride bytes apart.
template <class T> struct Span_140FA5160
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    T* End() const { return (T*)((char*)pData + (nStride ? nStride * nCount : (unsigned int)sizeof(T))); }
};
template <class T> inline T* Advance_140FA5160(T* p, unsigned int nStride) { return (T*)((char*)p + nStride); }

struct Entry_140FA5160
{
    char unk0x00[8];
    Id_140FA5160 nId;                           // 0x08
};
struct Table_140FA5160
{
    Entry_140FA5160* pEntries;                  // 0x00
    unsigned int nCount;                    // 0x08
};
struct PointGrid_140FA6C30;
struct Resource_140FA5160
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual const Table_140FA5160* GetTable();      // 0x18
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void* GetTransforms();          // 0x58
};
struct Class_140FA5160
{
    char unk0x00[8];
    int nId;                                // 0x08
};
struct Descriptor_140FA5160
{
    void* pUnknown00;
    Class_140FA5160* pClass;                    // 0x08
    char unk0x10[0x10];
    const PointGrid_140FA6C30* pShape;              // 0x20
    Resource_140FA5160* pResource;              // 0x28
};
struct Layer_140FA5160
{
    char unk0x00[0x18];
    Descriptor_140FA5160* pDescriptor;          // 0x18
};
struct Samplers_140FA5160
{
    Layer_140FA5160* pLayer;                    // 0x00
    void* pUnknown08;                       // 0x08
    Id_140FA5160* pIds;                         // 0x10
    unsigned int nCount;                    // 0x18
};

struct Value_140FA5160
{
    float x, y, z;

    Value_140FA5160();   // 0x00000001402DCFB0
};

struct Ids_140FA5160
{
    char unk0x00[0x18];
    const int* pValues;                     // 0x18
};
struct Weights_140FA5160;
struct Other_140FA5160;

// The nearest points of a shape found so far, and the shape they are on.
struct Object_140FAE170
{
    float fRadiusSquared;                   // 0x00
    float fInverseRadius;                   // 0x04
    float aFirst[3];                       // 0x08
    float aSecond[3];                      // 0x14
    char unk0x20[0x40];
    void* pUnknown;                         // 0x60: aligns the whole

    __forceinline Object_140FAE170(const PointGrid_140FA6C30* pShape, const Weights_140FA5160* pWeights, const Other_140FA5160* pOther, void* pTransforms, Index_140FA5160 nIndex, Value_140FA5160* pValues, int* pCounts)
    {
        new (this, Here()) Record_140FA6000((void*)pShape, (void*)pWeights, (void*)pOther, pTransforms, nIndex.nValue, pValues, pCounts);
    }
    __forceinline void Reset(float fRadius, int nId) { ((Spring_140FA5FB0*)this)->Reset(fRadius, nId); }
};
void sub_0000000140FAC150(const PointGrid_140FA6C30* pGrid, const Vector3_1408C1670* pPosition, float fRadius, Object_140FAE170* pSink);   // 0x0000000140FAC150

inline Index_140FA5160 FindId_140FA5160(const Table_140FA5160* pTable, Id_140FA5160 nId)
{
    if (nId.nValue)
    {
        for (unsigned int i = 0; i < pTable->nCount; ++i)
        {
            if (nId.nValue == pTable->pEntries[i].nId.nValue)
                return Index_140FA5160{(int)i};
        }
    }
    return (*(Index_140FA5160*)&g_0000000141C48F60);
}

template <class T> struct W_140FA5160 { T v; };
// 0x0000000140FA5160
bool sub_0000000140FA5160(Span_140FA5160<Value_140FA5160>* pOut, const Samplers_140FA5160* pSamplers, const Span_140FA5160<const Vector3_1408C1670>* pPositions, const Span_140FA5160<const float>* pRadii, const Weights_140FA5160* pWeights, Id_140FA5160 nId, const Ids_140FA5160* pIds, const Other_140FA5160* pOther, bool bSecond)
{
    if (!pSamplers || !pSamplers->pLayer || !pSamplers->pUnknown08)
        return false;
    const Descriptor_140FA5160* pDescriptor = pSamplers->pLayer->pDescriptor;
    if (!pDescriptor || (*(int*)&g_0000000141DCC0C4) != pDescriptor->pClass->nId)
        return false;
    const PointGrid_140FA6C30* pShape = pDescriptor->pShape;
    if (!pShape)
        return false;
    void* pTransforms = pDescriptor->pResource->GetTransforms();
    Index_140FA5160 nIndex = FindId_140FA5160(pDescriptor->pResource->GetTable(), nId);
    if (nIndex.nValue == (*(Index_140FA5160*)&g_0000000141C48F60).nValue)
        return false;
    Value_140FA5160 aValues[64];
    int aCounts[64];
    Value_140FA5160* pTo = pOut->pData;
    Value_140FA5160* const pEnd = pOut->End();
    const Vector3_1408C1670* pFrom = pPositions->pData;
    const float* pRadius = pRadii->pData;
    W_140FA5160<const int*> pId = {[&] { return pIds; }()->pValues};
    Object_140FAE170 tNearest(pShape, pWeights, pOther, pTransforms, nIndex, aValues, aCounts);
    while (pTo < pEnd)
    {
        tNearest.Reset(*pRadius, *pId.v);
        sub_0000000140FAC150(pShape, pFrom, *pRadius, &tNearest);
        *pTo = *(const Value_140FA5160*)(bSecond ? tNearest.aSecond : tNearest.aFirst);
        ++pTo;
        pFrom = Advance_140FA5160(pFrom, pPositions->nStride);
        pRadius = Advance_140FA5160(pRadius, pRadii->nStride);
        ++pId.v;
    }
    return true;
}
