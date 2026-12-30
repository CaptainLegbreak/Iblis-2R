#include <emmintrin.h>

struct Body_1407045C0
{
    int nIndex;                             // 0x000
    char aUnk0x004[0x2C];                   // 0x004
    __m128 vLinear;                         // 0x030
    __m128 vAngular;                        // 0x040
    char aUnk0x050[0x148];                  // 0x050
    unsigned short nGeneration;             // 0x198
    char aUnk0x19A[0x12];                   // 0x19A
    signed char nType;                      // 0x1AC
    char aUnk0x1AD[0x13];                   // 0x1AD
};
struct World_1407045C0
{
    char aUnk0x000[0x5F8];                  // 0x000
    Body_1407045C0* pBodies;                // 0x5F8
    char aUnk0x600[4];                      // 0x600
    int nBodies;                            // 0x604
};
struct BodyId_1407045C0
{
    int nIndex;                             // 0x00
    unsigned short nGeneration;             // 0x04
    unsigned short nWorld;                  // 0x06
};
#pragma pack(push, 4)
struct Bone_1407045C0
{
    char aUnk0x00[0x20];                    // 0x00
    float fStillTime;                       // 0x20
    float fLinearDamping;                   // 0x24
    float fAngularDamping;                  // 0x28
    char aUnk0x2C[8];                       // 0x2C
    BodyId_1407045C0 tBody;                 // 0x34
    int n3C;                                // 0x3C
};
#pragma pack(pop)
struct Skeleton_1407045C0
{
    char aUnk0x00[0x18];                    // 0x000
    Bone_1407045C0* pBones;                 // 0x018
    int n20;                                // 0x020
    int nBones;                             // 0x024
    char aUnk0x28[0x118];                   // 0x028
    Skeleton_1407045C0* pChild;             // 0x140
    void* p148;                             // 0x148
    Skeleton_1407045C0* pNext;              // 0x150

    Bone_1407045C0& GetBone(int nBone) { return pBones[nBone]; }
};

struct Item;
static Item** g_00000001418A7498;   // 0x00000001418A7498

// Writes the table, which tells the compiler that it is no constant.
void SetWorlds_1407045C0(Item** p) { g_00000001418A7498 = p; }
inline World_1407045C0* GetWorld(BodyId_1407045C0 tBody) { return reinterpret_cast<World_1407045C0*>(g_00000001418A7498[tBody.nWorld]); }
inline int GetType(BodyId_1407045C0 tBody)
{
    if (0x800 > tBody.nWorld)
    {
        World_1407045C0* pWorld = GetWorld(tBody);
        if (pWorld && static_cast<unsigned int>(tBody.nIndex) != 0xFFFFFFFF && tBody.nIndex >= 0 && tBody.nIndex < pWorld->nBodies
            && pWorld->pBodies[tBody.nIndex].nIndex == tBody.nIndex && tBody.nGeneration == GetWorld(tBody)->pBodies[tBody.nIndex].nGeneration)
            return GetWorld(tBody)->pBodies[tBody.nIndex].nType;
    }
    return 2;
}
// A view of an array, indexed by a 64-bit position.
template <class T> struct ArrayView { T* pData; __forceinline T& operator[](unsigned long long nIndex) const { return pData[nIndex]; } };
template <class T, class I> __forceinline T& At(T* pData, I nIndex) { ArrayView<T> tView; tView.pData = pData; const ArrayView<T>& rView = tView; return rView[(long long)nIndex]; }
struct Entry_1406F2780
{
    int nIndex;                         // 0x000
    char pad004[0x170 - 0x04];
    float fValue;                       // 0x170
    char pad174[0x198 - 0x174];
    unsigned short nGeneration;         // 0x198
    char pad19A[0x1C0 - 0x19A];
};
struct Table_1406F2780
{
    char pad000[0x5F8];
    Entry_1406F2780* pEntries;          // 0x5F8
    char pad600[0x604 - 0x600];
    int nCount;                         // 0x604
};
// Whether the bits are those of an ordinary number.
__forceinline bool IsFinite_1406F2780(float f)
{
    return (*(unsigned int*)&f & 0x7F800000) != 0x7F800000;
}

// Sets one of an entry's two numbers, when the handle is good and the number is finite and not negative.
// 0x00000001406F2780
static __declspec(noinline) void sub_00000001406F2780(unsigned long long nHandle, float fValue)
{
    if (0x800 > (unsigned short)(nHandle >> 48))
    {
        Table_1406F2780* pTable = reinterpret_cast<Table_1406F2780*>(g_00000001418A7498[(unsigned short)(nHandle >> 48)]);
        if (pTable && (unsigned int)nHandle != 0xFFFFFFFF)
        {
            int nIndex = (int)nHandle;
            Entry_1406F2780* pEntries;
            if (nIndex >= 0 && nIndex < pTable->nCount && pTable->pEntries[nIndex].nIndex == nIndex && (unsigned short)(nHandle >> 32) == At(pEntries = pTable->pEntries, nIndex).nGeneration)
            {
                if (IsFinite_1406F2780(fValue) && !(fValue < 0.0f))
                    At(pEntries, nIndex).fValue = fValue;
            }
        }
    }
}

struct Entry_1406F2810
{
    int nIndex;                         // 0x000
    char pad004[0x174 - 0x04];
    float fValue;                       // 0x174
    char pad178[0x198 - 0x178];
    unsigned short nGeneration;         // 0x198
    char pad19A[0x1C0 - 0x19A];
};
struct Table_1406F2810
{
    char pad000[0x5F8];
    Entry_1406F2810* pEntries;          // 0x5F8
    char pad600[0x604 - 0x600];
    int nCount;                         // 0x604
};
// Whether the bits are those of an ordinary number.
__forceinline bool IsFinite_1406F2810(float f)
{
    return (*(unsigned int*)&f & 0x7F800000) != 0x7F800000;
}

// Sets one of an entry's two numbers, when the handle is good and the number is finite and not negative.
// 0x00000001406F2810
static __declspec(noinline) void sub_00000001406F2810(unsigned long long nHandle, float fValue)
{
    if (0x800 > (unsigned short)(nHandle >> 48))
    {
        Table_1406F2810* pTable = reinterpret_cast<Table_1406F2810*>(g_00000001418A7498[(unsigned short)(nHandle >> 48)]);
        if (pTable && (unsigned int)nHandle != 0xFFFFFFFF)
        {
            int nIndex = (int)nHandle;
            Entry_1406F2810* pEntries;
            if (nIndex >= 0 && nIndex < pTable->nCount && pTable->pEntries[nIndex].nIndex == nIndex && (unsigned short)(nHandle >> 32) == At(pEntries = pTable->pEntries, nIndex).nGeneration)
            {
                if (IsFinite_1406F2810(fValue) && !(fValue < 0.0f))
                    At(pEntries, nIndex).fValue = fValue;
            }
        }
    }
}

// Gives the bones that move, and those of its children, their damping.
// 0x00000001407047E0
void sub_00000001407047E0(Skeleton_1407045C0* pSkeleton)
{
    const int nBones = pSkeleton->nBones;
    for (int i = 0; i < nBones; ++i)
    {
        const Bone_1407045C0* const pBone = &pSkeleton->GetBone(i);
        const BodyId_1407045C0 tBody = pBone->tBody;
        if (GetType(tBody) != 0)
            continue;
        sub_00000001406F2780(reinterpret_cast<const unsigned long long&>(tBody), pBone->fLinearDamping);
        sub_00000001406F2810(reinterpret_cast<const unsigned long long&>(tBody), pBone->fAngularDamping);
    }
    for (Skeleton_1407045C0* pChild = pSkeleton->pChild; pChild; pChild = pChild->pNext)
        sub_00000001407047E0(pChild);
}
