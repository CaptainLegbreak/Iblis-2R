namespace {
struct sub_0000000140FA5F20_Pair
{
    void* pFirst;
    void* pSecond;
};

struct sub_0000000140FA5F20_State
{
    float fSquared;
    float fInverse;
    sub_0000000140FA5F20_Pair tPair;
    char _18[0x10];
    int n28;
    int n2C;
    char _30[0x3C];
    int n6C;
};

// 0x0000000140FA5F20
static __declspec(noinline) void sub_0000000140FA5F20(sub_0000000140FA5F20_State* pState, float fValue, int nValue)
{
    pState->n28 = 0;
    pState->n2C = 0;
    pState->n6C = nValue;
    pState->fSquared = fValue * fValue;
    pState->fInverse = 1.0f / fValue;
    pState->tPair = {};
}
}
namespace {
struct Slot_140FA5F50
{
    void* pObject;

    Slot_140FA5F50() : pObject(nullptr) {}
};

struct Block_140FA5F50
{
    Slot_140FA5F50 aSlots[5];
};

struct Object_140FA5F50
{
    Block_140FA5F50 tBlock;  // 0x00
    void* pCurrent;         // 0x28
    void* pArg1;            // 0x30
    void* pArg2;            // 0x38
    void* pArg3;            // 0x40
    void* pArg4;            // 0x48
    int nArg5;              // 0x50
    void* pArg6;            // 0x58
    void* pArg7;            // 0x60
    int nCount;             // 0x68
    int nIndex;             // 0x6C

    Object_140FA5F50(void* pA1, void* pA2, void* pA3, void* pA4, int nA5, void* pA6, void* pA7);
};

// 0x0000000140FA5F50
__declspec(noinline) Object_140FA5F50::Object_140FA5F50(void* pA1, void* pA2, void* pA3, void* pA4, int nA5, void* pA6, void* pA7)
    : pCurrent(nullptr), pArg1(pA1), pArg2(pA2), pArg3(pA3), pArg4(pA4), nArg5(nA5), pArg6(pA6), pArg7(pA7), nCount(0), nIndex(-1)
{
}
struct Here {};
__forceinline void* operator_new_dummy() { return 0; }
}
__forceinline void* operator new(unsigned long long, void* p, Here) noexcept { return p; }
__forceinline void operator delete(void*, void*, Here) noexcept {}
struct Index_140FA5370 { int nValue; };
extern int g_0000000141C48F60;   // 0x0000000141C48F60
struct Id_140FA5370 { int nValue; };
struct sub_0000000140E88A70_Value;
extern sub_0000000140E88A70_Value g_0000000141DCC0C4;   // 0x0000000141DCC0C4

struct Vector3_1408C1670
{
    float x, y, z;
};
// A row of values nStride bytes apart.
template <class T> struct Span_140FA5370
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    T* End() const { return (T*)((char*)pData + (nStride ? nStride * nCount : (unsigned int)sizeof(T))); }
};
template <class T> inline T* Advance_140FA5370(T* p, unsigned int nStride) { return (T*)((char*)p + nStride); }

struct Entry_140FA5370
{
    char unk0x00[8];
    Id_140FA5370 nId;                           // 0x08
};
struct Table_140FA5370
{
    Entry_140FA5370* pEntries;                  // 0x00
    unsigned int nCount;                    // 0x08
};
struct PointGrid_140FA6C30;
struct Resource_140FA5370
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual const Table_140FA5370* GetTable();      // 0x18
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void* GetTransforms();          // 0x58
};
struct Class_140FA5370
{
    char unk0x00[8];
    int nId;                                // 0x08
};
struct Descriptor_140FA5370
{
    void* pUnknown00;
    Class_140FA5370* pClass;                    // 0x08
    char unk0x10[0x10];
    const PointGrid_140FA6C30* pShape;              // 0x20
    Resource_140FA5370* pResource;              // 0x28
};
struct Layer_140FA5370
{
    char unk0x00[0x18];
    Descriptor_140FA5370* pDescriptor;          // 0x18
};
struct Samplers_140FA5370
{
    Layer_140FA5370* pLayer;                    // 0x00
    void* pUnknown08;                       // 0x08
    Id_140FA5370* pIds;                         // 0x10
    unsigned int nCount;                    // 0x18
};

struct Value_140FA5370
{
    float x, y, z, w;

    Value_140FA5370();   // 0x00000001402DCFB0
};

struct Ids_140FA5370
{
    char unk0x00[0x18];
    const int* pValues;                     // 0x18
};
struct Weights_140FA5370;
struct Other_140FA5370;

// The nearest points of a shape found so far, and the shape they are on.
struct Object_140FAE0A0
{
    float fRadiusSquared;                   // 0x00
    float fInverseRadius;                   // 0x04
    float aFirst[4];                       // 0x08
    float aSecond[4];                      // 0x18
    char unk0x28[0x40];
    void* pUnknown;                         // 0x68: aligns the whole

    __forceinline Object_140FAE0A0(const PointGrid_140FA6C30* pShape, const Weights_140FA5370* pWeights, const Other_140FA5370* pOther, void* pTransforms, Index_140FA5370 nIndex, Value_140FA5370* pValues, int* pCounts)
    {
        new (this, Here()) Object_140FA5F50((void*)pShape, (void*)pWeights, (void*)pOther, pTransforms, nIndex.nValue, pValues, pCounts);
    }
    __forceinline void Reset(float fRadius, int nId) { sub_0000000140FA5F20((sub_0000000140FA5F20_State*)this, fRadius, nId); }
};
void sub_0000000140FAC560(const PointGrid_140FA6C30* pGrid, const Vector3_1408C1670* pPosition, float fRadius, Object_140FAE0A0* pSink);   // 0x0000000140FAC560

inline Index_140FA5370 FindId_140FA5370(const Table_140FA5370* pTable, Id_140FA5370 nId)
{
    if (nId.nValue)
    {
        for (unsigned int i = 0; i < pTable->nCount; ++i)
        {
            if (nId.nValue == pTable->pEntries[i].nId.nValue)
                return Index_140FA5370{(int)i};
        }
    }
    return (*(Index_140FA5370*)&g_0000000141C48F60);
}

template <class T> struct W_140FA5370 { T v; };
// 0x0000000140FA5370
bool sub_0000000140FA5370(Span_140FA5370<Value_140FA5370>* pOut, const Samplers_140FA5370* pSamplers, const Span_140FA5370<const Vector3_1408C1670>* pPositions, const Span_140FA5370<const float>* pRadii, const Weights_140FA5370* pWeights, Id_140FA5370 nId, const Ids_140FA5370* pIds, const Other_140FA5370* pOther, bool bSecond)
{
    if (!pSamplers || !pSamplers->pLayer || !pSamplers->pUnknown08)
        return false;
    const Descriptor_140FA5370* pDescriptor = pSamplers->pLayer->pDescriptor;
    if (!pDescriptor || (*(int*)&g_0000000141DCC0C4) != pDescriptor->pClass->nId)
        return false;
    const PointGrid_140FA6C30* pShape = pDescriptor->pShape;
    if (!pShape)
        return false;
    void* pTransforms = pDescriptor->pResource->GetTransforms();
    Index_140FA5370 nIndex = FindId_140FA5370(pDescriptor->pResource->GetTable(), nId);
    if (nIndex.nValue == (*(Index_140FA5370*)&g_0000000141C48F60).nValue)
        return false;
    Value_140FA5370 aValues[64];
    int aCounts[64];
    Value_140FA5370* pTo = pOut->pData;
    Value_140FA5370* const pEnd = pOut->End();
    const Vector3_1408C1670* pFrom = pPositions->pData;
    const float* pRadius = pRadii->pData;
    W_140FA5370<const int*> pId = {[&] { return pIds; }()->pValues};
    Object_140FAE0A0 tNearest(pShape, pWeights, pOther, pTransforms, nIndex, aValues, aCounts);
    while (pTo < pEnd)
    {
        tNearest.Reset(*pRadius, *pId.v);
        sub_0000000140FAC560(pShape, pFrom, *pRadius, &tNearest);
        *pTo = *(const Value_140FA5370*)(bSecond ? tNearest.aSecond : tNearest.aFirst);
        ++pTo;
        pFrom = Advance_140FA5370(pFrom, pPositions->nStride);
        pRadius = Advance_140FA5370(pRadius, pRadii->nStride);
        ++pId.v;
    }
    return true;
}
