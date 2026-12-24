#include <string.h>
// Known code of a callee: like the image's link step, the compiler then knows which registers it leaves alone.
namespace Known_1404BA490
{
struct __declspec(align(16)) Matrix_1404BA490 {
    float m[4][4];
};

#pragma pack(push, 4)
struct Transform_1404BA490 {
    Matrix_1404BA490 tCurrent;     // 0x00
    Matrix_1404BA490 tLatest;      // 0x40
    Matrix_1404BA490 tPrevious;    // 0x80
    unsigned int nFlags;           // 0xC0
};
#pragma pack(pop)

// 0x00000001404BA490
static __declspec(noinline) void sub_00000001404BA490(Transform_1404BA490* pTransform, const Matrix_1404BA490* pMatrix)
{
    pTransform->tCurrent = *pMatrix;
    if ((pTransform->nFlags & 0xFFFFF) == 0xFFFFF) {
        pTransform->tPrevious = pTransform->tLatest;
        pTransform->tLatest = *pMatrix;
    }
}
}

#pragma intrinsic(strlen)

struct Pool_140175400;
struct Pool_140523940;
struct Registry_140175400
{
    Pool_140175400& Assure();   // 0x0000000140175400
};
struct Registry_140523940
{
    Pool_140523940& Assure();   // 0x0000000140523940
};
struct World_14080BA10
{
    char pad00[0x30];
    unsigned int* pBegin;                       // 0x30
    unsigned int* pEnd;                         // 0x38

    bool Valid(unsigned int nEntity) const
    {
        const unsigned long long nIndex = nEntity & 0xFFFFF;
        return nIndex < (unsigned long long)(pEnd - pBegin) && pBegin[nIndex] == nEntity;
    }
};
void* sub_000000014066B4D0();   // 0x000000014066B4D0
void* sub_000000014080AE50(void* pOwner, void* pSource, void** ppOut);   // 0x000000014080AE50
// iblis: differs this unit's own types for the same values
unsigned int sub_000000014050DC70(World_14080BA10* pWorld);   // 0x000000014050DC70
// iblis: differs this unit's own types for the same values
struct Record_1405D50C0;
struct Table_1405D50C0;
Record_1405D50C0* sub_00000001404E5750(Table_1405D50C0* pTable, void* pSource, unsigned int nHandle);   // 0x00000001404E5750
static __forceinline Record_1405D50C0* Call_00000001404E5750(Table_1405D50C0* a0, void* a1, unsigned int a2) { return sub_00000001404E5750(a0, a1, a2); }
void sub_000000014069B910(Record_1405D50C0* pRecord, World_14080BA10* pWorld, unsigned int nEntity, unsigned int nParent);   // 0x000000014069B910
struct Transform_1404BA490;
struct Matrix_1404BA490;
void* sub_00000001404F0670(Pool_140523940* pPool, World_14080BA10* pWorld, unsigned int nEntity);   // 0x00000001404F0670
// iblis: differs this unit's own types for the same values
static __forceinline void* Call_00000001404F0670(Pool_140523940* a0, World_14080BA10* a1, unsigned int a2) { return sub_00000001404F0670(a0, a1, a2); }
void sub_00000001400648B0(void* pString, const char* pText, unsigned long long nLength);   // 0x00000001400648B0
// iblis: differs this unit's own types for the same values
struct Model_14080BA10
{
    void* pModel;                               // 0x00
    char pad08[0x18];
    int nLayer;                                 // 0x20
};
Model_14080BA10* sub_000000014058D6E0(World_14080BA10* pWorld, unsigned int nEntity);   // 0x000000014058D6E0
// iblis: differs this unit's own types for the same values

// Creates an entity for a model with its transform, parent and (under a live parent) name. Returns the null entity when
// the model can't be had.
// 0x000000014080BA10
unsigned int sub_000000014080BA10(void* pOwner, void* pSource, const Matrix_1404BA490* pMatrix, unsigned int nParent, const char* szName, unsigned char nLayer)
{
    World_14080BA10* pWorld = (World_14080BA10*)sub_000000014066B4D0();
    void* pOut = nullptr;
    void* pModel = sub_000000014080AE50(pOwner, pSource, &pOut);
    if (pModel)
    {
        unsigned int nEntity = sub_000000014050DC70(pWorld);
        Record_1405D50C0* pRecord = Call_00000001404E5750((Table_1405D50C0*)&((Registry_140175400*)pWorld)->Assure(), pWorld, nEntity);
        sub_000000014069B910(pRecord, pWorld, nEntity, nParent);
        Known_1404BA490::sub_00000001404BA490((Known_1404BA490::Transform_1404BA490*)((Transform_1404BA490*)pRecord), (const Known_1404BA490::Matrix_1404BA490*)pMatrix);
        if (pWorld->Valid(nParent) && szName && *szName)
        {
            void* pString = Call_00000001404F0670(&((Registry_140523940*)pWorld)->Assure(), pWorld, nEntity);
            sub_00000001400648B0(pString, szName, *szName ? strlen(szName) : 0);
        }
        Model_14080BA10* p = sub_000000014058D6E0(pWorld, nEntity);
        p->nLayer = nLayer + 1;
        p->pModel = pModel;
        return nEntity;
    }
    return 0xFFFFF;
}
