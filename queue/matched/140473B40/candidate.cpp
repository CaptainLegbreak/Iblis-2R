#include "D2Assert.h"

// Runs the check against the second list of the object's lists, then against the first when that finds nothing.
struct Lists_140473B40
{
    void* p00;   // 0x00
    void* pFirst;   // 0x08
    void* pSecond;   // 0x10
};
struct Unit
{
    char unk0x000[0x100];
    Lists_140473B40* pLists;   // 0x100
};
struct D2SkillStrc;
int sub_0000000140473A00(Unit* pUnit, D2SkillStrc* pSkill);   // 0x0000000140473A00

// 0x0000000140473B40
int sub_0000000140473B40(Unit* pObject)
{
    D2_ASSERT(pObject);
    Lists_140473B40* pLists = pObject->pLists;
    auto value1 = pLists->pSecond;
    int nResult = sub_0000000140473A00(pObject, (D2SkillStrc*)value1);
    if (nResult)
        return nResult;
    auto value2 = pObject->pLists->pFirst;
    return sub_0000000140473A00(pObject, (D2SkillStrc*)value2);
}
