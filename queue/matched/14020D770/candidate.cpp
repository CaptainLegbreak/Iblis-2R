#include "D2Assert.h"

struct List { char pad[0x1C]; int nRef; };
struct sub_000000014020D770_Obj { char pad[0x88]; List* pData; char pad2[0x12D]; unsigned char nType; };
void STATLIST_FreeStatList(unsigned char v,List*self);   // 0x000000014020D610

// 0x000000014020D770
void sub_000000014020D770(sub_000000014020D770_Obj* pObj)
{
    D2_ASSERT(pObj);
    if (pObj->pData)
    {
        if (pObj->pData->nRef < 0)
            STATLIST_FreeStatList(pObj->nType, pObj->pData);
        pObj->pData = 0;
    }
}
