namespace {
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct Vec3_14102A280
{
    float x, y, z;

    Vec3_14102A280() {}
    Vec3_14102A280(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
};

// What the spring pulls towards.
struct Target_14102A280
{
    void* pObject;                          // 0x00

    void Clear() { memset(this, 0, sizeof(*this)); }
};

// A spring on a vector: how hard it pulls, where to, and how.
struct Spring_14102A280
{
    float fSquared;                         // 0x00
    float fInverse;                         // 0x04
    Vec3_14102A280 tVelocity;               // 0x08
    char unk0x14[0xC];
    Target_14102A280 tTarget;                          // 0x20
    char unk0x28[0x3C];
    int nMode;                              // 0x64

    void Reset(float fRate, int nNewMode);
};

// 0x000000014102A280
__declspec(noinline) void Spring_14102A280::Reset(float fRate, int nNewMode)
{
    fSquared = fRate * fRate;
    fInverse = 1.0f / fRate;
    tVelocity = Vec3_14102A280(0.0f, 0.0f, 0.0f);
    nMode = nNewMode;
    tTarget.Clear();
}
}
namespace {
struct Record_14102A2D0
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

    Record_14102A2D0(void* pFirstIn, void* pSecondIn, void* pThirdIn, void* pFourthIn, int nValueIn, void* pFifthIn,
                     void* pSixthIn);
};

// 0x000000014102A2D0
__declspec(noinline) Record_14102A2D0::Record_14102A2D0(void* pFirstIn, void* pSecondIn, void* pThirdIn, void* pFourthIn, int nValueIn,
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
struct Index_141029430 { int nValue; };
extern int g_0000000141D38140;   // 0x0000000141D38140
// iblis: differs the "not found" index is an index object, not a plain int
struct Id_141029430 { int nValue; };
struct sub_0000000140F0CDA0_Value;
extern sub_0000000140F0CDA0_Value g_0000000141EBB498;   // 0x0000000141EBB498
// iblis: differs only the 32-bit id is read here

struct Position_141029430
{
    float x, y, z;
};
// A row of values nStride bytes apart.
template <class T> struct Span_141029430
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    T* End() const { return (T*)((char*)pData + (nStride ? nStride * nCount : (unsigned int)sizeof(T))); }
};
template <class T> inline T* Advance_141029430(T* p, unsigned int nStride) { return (T*)((char*)p + nStride); }

struct Entry_141029430
{
    char unk0x00[8];
    Id_141029430 nId;                           // 0x08
};
struct Table_141029430
{
    Entry_141029430* pEntries;                  // 0x00
    unsigned int nCount;                    // 0x08
};
struct Shape_141029430;
struct Resource_141029430
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual const Table_141029430* GetTable();      // 0x18
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void* GetTransforms();          // 0x58
};
struct Class_141029430
{
    char unk0x00[8];
    int nId;                                // 0x08
};
struct Descriptor_141029430
{
    void* pUnknown00;
    Class_141029430* pClass;                    // 0x08
    char unk0x10[0x10];
    const Shape_141029430* pShape;              // 0x20
    Resource_141029430* pResource;              // 0x28
};
struct Layer_141029430
{
    char unk0x00[0x18];
    Descriptor_141029430* pDescriptor;          // 0x18
};
struct Samplers_141029430
{
    Layer_141029430* pLayer;                    // 0x00
    void* pUnknown08;                       // 0x08
    Id_141029430* pIds;                         // 0x10
    unsigned int nCount;                    // 0x18
};

struct Value_141029430
{
    float x, y, z;

    Value_141029430();   // 0x00000001403264A0
};

struct Ids_141029430
{
    char unk0x00[0x18];
    const int* pValues;                     // 0x18
};
struct Weights_141029430;
struct Other_141029430;

// The nearest points of a shape found so far, and the shape they are on.
struct Nearest_141029430
{
    float fRadiusSquared;                   // 0x00
    float fInverseRadius;                   // 0x04
    float aFirst[3];                       // 0x08
    float aSecond[3];                      // 0x14
    char unk0x20[0x40];
    void* pUnknown;                         // 0x60: aligns the whole

    __forceinline Nearest_141029430(const Shape_141029430* pShape, const Weights_141029430* pWeights, const Other_141029430* pOther, void* pTransforms, Index_141029430 nIndex, Value_141029430* pValues, int* pCounts)
    {
        new (this, Here()) Record_14102A2D0((void*)pShape, (void*)pWeights, (void*)pOther, pTransforms, nIndex.nValue, pValues, pCounts);
    }
    __forceinline void Reset(float fRadius, int nId) { ((Spring_14102A280*)this)->Reset(fRadius, nId); }
};
void sub_0000000141030420(const Shape_141029430* pShape, const Position_141029430* pPoint, float fRadius, Nearest_141029430* pNearest);   // 0x0000000141030420

inline Index_141029430 FindId_141029430(const Table_141029430* pTable, Id_141029430 nId)
{
    if (nId.nValue)
    {
        for (unsigned int i = 0; i < pTable->nCount; ++i)
        {
            if (nId.nValue == pTable->pEntries[i].nId.nValue)
                return Index_141029430{(int)i};
        }
    }
    return (*(Index_141029430*)&g_0000000141D38140);
}

template <class T> struct W_141029430 { T v; };
// 0x0000000141029430
bool sub_0000000141029430(Span_141029430<Value_141029430>* pOut, const Samplers_141029430* pSamplers, const Span_141029430<const Position_141029430>* pPositions, const Span_141029430<const float>* pRadii, const Weights_141029430* pWeights, Id_141029430 nId, const Ids_141029430* pIds, const Other_141029430* pOther, bool bSecond)
{
    if (!pSamplers || !pSamplers->pLayer || !pSamplers->pUnknown08)
        return false;
    const Descriptor_141029430* pDescriptor = pSamplers->pLayer->pDescriptor;
    if (!pDescriptor || (*(int*)&g_0000000141EBB498) != pDescriptor->pClass->nId)
        return false;
    const Shape_141029430* pShape = pDescriptor->pShape;
    if (!pShape)
        return false;
    void* pTransforms = pDescriptor->pResource->GetTransforms();
    Index_141029430 nIndex = FindId_141029430(pDescriptor->pResource->GetTable(), nId);
    if (nIndex.nValue == (*(Index_141029430*)&g_0000000141D38140).nValue)
        return false;
    Value_141029430 aValues[64];
    int aCounts[64];
    Value_141029430* pTo = pOut->pData;
    Value_141029430* const pEnd = pOut->End();
    const Position_141029430* pFrom = pPositions->pData;
    const float* pRadius = pRadii->pData;
    W_141029430<const int*> pId = {[&] { return pIds; }()->pValues};
    Nearest_141029430 tNearest(pShape, pWeights, pOther, pTransforms, nIndex, aValues, aCounts);
    while (pTo < pEnd)
    {
        tNearest.Reset(*pRadius, *pId.v);
        sub_0000000141030420(pShape, pFrom, *pRadius, &tNearest);
        *pTo = *(const Value_141029430*)(bSecond ? tNearest.aSecond : tNearest.aFirst);
        ++pTo;
        pFrom = Advance_141029430(pFrom, pPositions->nStride);
        pRadius = Advance_141029430(pRadius, pRadii->nStride);
        ++pId.v;
    }
    return true;
}
