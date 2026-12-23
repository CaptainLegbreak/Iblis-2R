namespace {
struct sub_000000014102A1F0_Pair
{
    void* pFirst;
    void* pSecond;
};

struct sub_000000014102A1F0_State
{
    float fSquared;
    float fInverse;
    sub_000000014102A1F0_Pair tPair;
    char _18[0x10];
    int n28;
    int n2C;
    char _30[0x3C];
    int n6C;
};

// 0x000000014102A1F0
static __declspec(noinline) void sub_000000014102A1F0(sub_000000014102A1F0_State* pState, float fValue, int nValue)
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
struct Slot_14102A220
{
    void* pObject;

    Slot_14102A220() : pObject(nullptr) {}
};

struct Block_14102A220
{
    Slot_14102A220 aSlots[5];
};

struct Object_14102A220
{
    Block_14102A220 tBlock;  // 0x00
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

    Object_14102A220(void* pA1, void* pA2, void* pA3, void* pA4, int nA5, void* pA6, void* pA7);
};

// 0x000000014102A220
__declspec(noinline) Object_14102A220::Object_14102A220(void* pA1, void* pA2, void* pA3, void* pA4, int nA5, void* pA6, void* pA7)
    : pCurrent(nullptr), pArg1(pA1), pArg2(pA2), pArg3(pA3), pArg4(pA4), nArg5(nA5), pArg6(pA6), pArg7(pA7), nCount(0), nIndex(-1)
{
}
struct Here {};
__forceinline void* operator_new_dummy() { return 0; }
}
__forceinline void* operator new(unsigned long long, void* p, Here) noexcept { return p; }
__forceinline void operator delete(void*, void*, Here) noexcept {}
struct Index_141029640 { int nValue; };
extern int g_0000000141D38140;   // 0x0000000141D38140
// iblis: differs the "not found" index is an index object, not a plain int
struct Id_141029640 { int nValue; };
struct sub_0000000140F0CDA0_Value;
extern sub_0000000140F0CDA0_Value g_0000000141EBB498;   // 0x0000000141EBB498
// iblis: differs only the 32-bit id is read here

struct Position_141029640
{
    float x, y, z;
};
// A row of values nStride bytes apart.
template <class T> struct Span_141029640
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    T* End() const { return (T*)((char*)pData + (nStride ? nStride * nCount : (unsigned int)sizeof(T))); }
};
template <class T> inline T* Advance_141029640(T* p, unsigned int nStride) { return (T*)((char*)p + nStride); }

struct Entry_141029640
{
    char unk0x00[8];
    Id_141029640 nId;                           // 0x08
};
struct Table_141029640
{
    Entry_141029640* pEntries;                  // 0x00
    unsigned int nCount;                    // 0x08
};
struct Shape_141029640;
struct Resource_141029640
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual const Table_141029640* GetTable();      // 0x18
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void* GetTransforms();          // 0x58
};
struct Class_141029640
{
    char unk0x00[8];
    int nId;                                // 0x08
};
struct Descriptor_141029640
{
    void* pUnknown00;
    Class_141029640* pClass;                    // 0x08
    char unk0x10[0x10];
    const Shape_141029640* pShape;              // 0x20
    Resource_141029640* pResource;              // 0x28
};
struct Layer_141029640
{
    char unk0x00[0x18];
    Descriptor_141029640* pDescriptor;          // 0x18
};
struct Samplers_141029640
{
    Layer_141029640* pLayer;                    // 0x00
    void* pUnknown08;                       // 0x08
    Id_141029640* pIds;                         // 0x10
    unsigned int nCount;                    // 0x18
};

struct Value_141029640
{
    float x, y, z, w;

    Value_141029640();   // 0x00000001403264A0
};

struct Ids_141029640
{
    char unk0x00[0x18];
    const int* pValues;                     // 0x18
};
struct Weights_141029640;
struct Other_141029640;

// The nearest points of a shape found so far, and the shape they are on.
struct Nearest_141029640
{
    float fRadiusSquared;                   // 0x00
    float fInverseRadius;                   // 0x04
    float aFirst[4];                       // 0x08
    float aSecond[4];                      // 0x18
    char unk0x28[0x40];
    void* pUnknown;                         // 0x68: aligns the whole

    __forceinline Nearest_141029640(const Shape_141029640* pShape, const Weights_141029640* pWeights, const Other_141029640* pOther, void* pTransforms, Index_141029640 nIndex, Value_141029640* pValues, int* pCounts)
    {
        new (this, Here()) Object_14102A220((void*)pShape, (void*)pWeights, (void*)pOther, pTransforms, nIndex.nValue, pValues, pCounts);
    }
    __forceinline void Reset(float fRadius, int nId) { sub_000000014102A1F0((sub_000000014102A1F0_State*)this, fRadius, nId); }
};
void sub_0000000141030830(const Shape_141029640* pShape, const Position_141029640* pPoint, float fRadius, Nearest_141029640* pNearest);   // 0x0000000141030830

inline Index_141029640 FindId_141029640(const Table_141029640* pTable, Id_141029640 nId)
{
    if (nId.nValue)
    {
        for (unsigned int i = 0; i < pTable->nCount; ++i)
        {
            if (nId.nValue == pTable->pEntries[i].nId.nValue)
                return Index_141029640{(int)i};
        }
    }
    return (*(Index_141029640*)&g_0000000141D38140);
}

template <class T> struct W_141029640 { T v; };
// 0x0000000141029640
bool sub_0000000141029640(Span_141029640<Value_141029640>* pOut, const Samplers_141029640* pSamplers, const Span_141029640<const Position_141029640>* pPositions, const Span_141029640<const float>* pRadii, const Weights_141029640* pWeights, Id_141029640 nId, const Ids_141029640* pIds, const Other_141029640* pOther, bool bSecond)
{
    if (!pSamplers || !pSamplers->pLayer || !pSamplers->pUnknown08)
        return false;
    const Descriptor_141029640* pDescriptor = pSamplers->pLayer->pDescriptor;
    if (!pDescriptor || (*(int*)&g_0000000141EBB498) != pDescriptor->pClass->nId)
        return false;
    const Shape_141029640* pShape = pDescriptor->pShape;
    if (!pShape)
        return false;
    void* pTransforms = pDescriptor->pResource->GetTransforms();
    Index_141029640 nIndex = FindId_141029640(pDescriptor->pResource->GetTable(), nId);
    if (nIndex.nValue == (*(Index_141029640*)&g_0000000141D38140).nValue)
        return false;
    Value_141029640 aValues[64];
    int aCounts[64];
    Value_141029640* pTo = pOut->pData;
    Value_141029640* const pEnd = pOut->End();
    const Position_141029640* pFrom = pPositions->pData;
    const float* pRadius = pRadii->pData;
    W_141029640<const int*> pId = {[&] { return pIds; }()->pValues};
    Nearest_141029640 tNearest(pShape, pWeights, pOther, pTransforms, nIndex, aValues, aCounts);
    while (pTo < pEnd)
    {
        tNearest.Reset(*pRadius, *pId.v);
        sub_0000000141030830(pShape, pFrom, *pRadius, &tNearest);
        *pTo = *(const Value_141029640*)(bSecond ? tNearest.aSecond : tNearest.aFirst);
        ++pTo;
        pFrom = Advance_141029640(pFrom, pPositions->nStride);
        pRadius = Advance_141029640(pRadius, pRadii->nStride);
        ++pId.v;
    }
    return true;
}
