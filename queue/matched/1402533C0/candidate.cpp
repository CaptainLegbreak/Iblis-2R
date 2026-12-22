#include "D2Assert.h"

struct sub_00000001402533C0_Data { char pad[0x1C]; int nRef; };
struct sub_00000001402533C0_Obj { char pad[0x88]; sub_00000001402533C0_Data* pData; char pad2[0x12D]; unsigned char nType; };
void STATLIST_FreeStatList(unsigned char nType, sub_00000001402533C0_Data* pData);   // 0x0000000140253270

// 0x00000001402533C0
void sub_00000001402533C0(sub_00000001402533C0_Obj* pObj)
{
    D2_ASSERT(pObj);
    if (pObj->pData)
    {
        if (pObj->pData->nRef < 0)
            STATLIST_FreeStatList(pObj->nType, pObj->pData);
        pObj->pData = 0;
    }
}
