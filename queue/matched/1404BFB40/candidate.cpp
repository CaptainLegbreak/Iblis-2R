#include "D2Assert.h"

// Runs the check against the second list of the object's lists, then against the first when that finds nothing.
struct Lists_1404BFB40
{
    void* p00;   // 0x00
    void* pFirst;   // 0x08
    void* pSecond;   // 0x10
};
struct Unit
{
    char unk0x000[0x100];
    Lists_1404BFB40* pLists;   // 0x100
};
struct D2SkillStrc;
int sub_00000001404BFA00(Unit* pUnit, D2SkillStrc* pSkill);   // 0x00000001404BFA00

// 0x00000001404BFB40
int sub_00000001404BFB40(Unit* pObject)
{
    D2_ASSERT(pObject);
    Lists_1404BFB40* pLists = pObject->pLists;
    auto value1 = pLists->pSecond;
    int nResult = sub_00000001404BFA00(pObject, (D2SkillStrc*)value1);
    if (nResult)
        return nResult;
    auto value2 = pObject->pLists->pFirst;
    return sub_00000001404BFA00(pObject, (D2SkillStrc*)value2);
}
