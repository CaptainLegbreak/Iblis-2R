#include <string.h>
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
unsigned int sub_000000014057C680(World_14087CC20* pWorld);   // 0x000000014057C680
struct Record_140644A30;
struct Table_140644A30;
Record_140644A30* sub_0000000140554000(Table_140644A30* pTable, void* pSource, unsigned int nHandle);   // 0x0000000140554000
static __forceinline Record_140644A30* Call_0000000140554000(Table_140644A30* a0, void* a1, unsigned int a2) { return sub_0000000140554000(a0, a1, a2); }
void sub_000000014070B5E0(Record_140644A30* pRecord, World_14087CC20* pWorld, unsigned int nEntity, unsigned int nParent);   // 0x000000014070B5E0
struct Transform_140528D70;
struct Matrix_140528D70;
void sub_0000000140528D70(Transform_140528D70* pTransform, const Matrix_140528D70* pMatrix);   // 0x0000000140528D70
void* sub_000000014055EFE0(Pool_1405922D0* pPool, World_14087CC20* pWorld, unsigned int nEntity);   // 0x000000014055EFE0
static __forceinline void* Call_000000014055EFE0(Pool_1405922D0* a0, World_14087CC20* a1, unsigned int a2) { return sub_000000014055EFE0(a0, a1, a2); }
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
struct Model_14087CC20
{
    void* pModel;                               // 0x00
    char pad08[0x18];
    int nLayer;                                 // 0x20
};
Model_14087CC20* sub_00000001405FC4D0(World_14087CC20* pWorld, unsigned int nEntity);   // 0x00000001405FC4D0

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
        sub_0000000140528D70((Transform_140528D70*)pRecord, pMatrix);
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
