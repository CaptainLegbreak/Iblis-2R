#include <string.h>
// Known code of a callee: like the image's link step, the compiler then knows which registers it leaves alone.
namespace Known_140528D70
{
struct __declspec(align(16)) Matrix_140528D70 {
    float m[4][4];
};

#pragma pack(push, 4)
struct Transform_140528D70 {
    Matrix_140528D70 tCurrent;     // 0x00
    Matrix_140528D70 tLatest;      // 0x40
    Matrix_140528D70 tPrevious;    // 0x80
    unsigned int nFlags;           // 0xC0
};
#pragma pack(pop)

// 0x0000000140528D70
static __declspec(noinline) void sub_0000000140528D70(Transform_140528D70* pTransform, const Matrix_140528D70* pMatrix)
{
    pTransform->tCurrent = *pMatrix;
    if ((pTransform->nFlags & 0xFFFFF) == 0xFFFFF) {
        pTransform->tPrevious = pTransform->tLatest;
        pTransform->tLatest = *pMatrix;
    }
}
}

#pragma intrinsic(strlen)

struct Pool_1401B2D50;
struct Pool_1405922D0;
struct Registry_1401B2D50
{
    Pool_1401B2D50& Assure();   // 0x00000001401B2D50
};
struct Registry_1405922D0
{
    Pool_1405922D0& Assure();   // 0x00000001405922D0
};
struct World_14087CC20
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
void* sub_00000001406DB100();   // 0x00000001406DB100
void* sub_000000014087C060(void* pOwner, void* pSource, void** ppOut);   // 0x000000014087C060
// iblis: differs this unit's own types for the same values
unsigned int sub_000000014057C680(World_14087CC20* pWorld);   // 0x000000014057C680
// iblis: differs this unit's own types for the same values
struct Record_140644A30;
struct Table_140644A30;
Record_140644A30* sub_0000000140554000(Table_140644A30* pTable, void* pSource, unsigned int nHandle);   // 0x0000000140554000
static __forceinline Record_140644A30* Call_0000000140554000(Table_140644A30* a0, void* a1, unsigned int a2) { return sub_0000000140554000(a0, a1, a2); }
void sub_000000014070B5E0(Record_140644A30* pRecord, World_14087CC20* pWorld, unsigned int nEntity, unsigned int nParent);   // 0x000000014070B5E0
struct Transform_140528D70;
struct Matrix_140528D70;
void* sub_000000014055EFE0(Pool_1405922D0* pPool, World_14087CC20* pWorld, unsigned int nEntity);   // 0x000000014055EFE0
// iblis: differs this unit's own types for the same values
static __forceinline void* Call_000000014055EFE0(Pool_1405922D0* a0, World_14087CC20* a1, unsigned int a2) { return sub_000000014055EFE0(a0, a1, a2); }
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
// iblis: differs this unit's own types for the same values
struct Model_14087CC20
{
    void* pModel;                               // 0x00
    char pad08[0x18];
    int nLayer;                                 // 0x20
};
Model_14087CC20* sub_00000001405FC4D0(World_14087CC20* pWorld, unsigned int nEntity);   // 0x00000001405FC4D0
// iblis: differs this unit's own types for the same values

// Creates an entity for a model with its transform, parent and (under a live parent) name. Returns the null entity when
// the model can't be had.
// 0x000000014087CC20
unsigned int sub_000000014087CC20(void* pOwner, void* pSource, const Matrix_140528D70* pMatrix, unsigned int nParent, const char* szName, unsigned char nLayer)
{
    World_14087CC20* pWorld = (World_14087CC20*)sub_00000001406DB100();
    void* pOut = nullptr;
    void* pModel = sub_000000014087C060(pOwner, pSource, &pOut);
    if (pModel)
    {
        unsigned int nEntity = sub_000000014057C680(pWorld);
        Record_140644A30* pRecord = Call_0000000140554000((Table_140644A30*)&((Registry_1401B2D50*)pWorld)->Assure(), pWorld, nEntity);
        sub_000000014070B5E0(pRecord, pWorld, nEntity, nParent);
        Known_140528D70::sub_0000000140528D70((Known_140528D70::Transform_140528D70*)((Transform_140528D70*)pRecord), (const Known_140528D70::Matrix_140528D70*)pMatrix);
        if (pWorld->Valid(nParent) && szName && *szName)
        {
            void* pString = Call_000000014055EFE0(&((Registry_1405922D0*)pWorld)->Assure(), pWorld, nEntity);
            sub_0000000140069E00(pString, szName, *szName ? strlen(szName) : 0);
        }
        Model_14087CC20* p = sub_00000001405FC4D0(pWorld, nEntity);
        p->nLayer = nLayer + 1;
        p->pModel = pModel;
        return nEntity;
    }
    return 0xFFFFF;
}
