#include "D2Assert.h"

// Runs the check against the second list of the object's lists, then against the first when that finds nothing.
struct Lists_1404BFB40
{
    void* p00;   // 0x00
    void* pFirst;   // 0x08
    void* pSecond;   // 0x10
};
struct Object_1404BFB40
{
    char unk0x000[0x100];
    Lists_1404BFB40* pLists;   // 0x100
};
int sub_00000001404BFA00(Object_1404BFB40* pObject, void* pList);   // 0x00000001404BFA00

// 0x00000001404BFB40
int sub_00000001404BFB40(Object_1404BFB40* pObject)
{
    D2_ASSERT(pObject);
    Lists_1404BFB40* pLists = pObject->pLists;
    int nResult = sub_00000001404BFA00(pObject, pLists->pSecond);
    if (nResult)
        return nResult;
    return sub_00000001404BFA00(pObject, pObject->pLists->pFirst);
}
