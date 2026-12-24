#include "D2Assert.h"
struct sub_00000001400D03A0_Info
{
    char pad00[0x85];
    unsigned char aFlags[0xE9 - 0x85];      // 0x85, indexed by mode
    unsigned char nIdleStage;               // 0xE9
    unsigned char nStage;                   // 0xEA
    unsigned char nActiveStage;             // 0xEB
};

struct sub_00000001400D03A0_Object
{
    char pad00[0x0C];
    unsigned int nMode;                     // 0x0C
    sub_00000001400D03A0_Info** ppInfo;     // 0x10
    char pad18[0x5C - 0x18];
    int nTicks;                             // 0x5C
    char pad60[0x124 - 0x60];
    unsigned int dwFlags;                   // 0x124
};

struct Registry_140244490
{
    char pad00[0x148];
    char tList[1];                          // 0x148
};

void sub_0000000140237A30(sub_00000001400D03A0_Object* pObject);   // 0x0000000140237A30
void sub_00000001400CB3B0(sub_00000001400D03A0_Object* pObject);   // 0x00000001400CB3B0
void sub_0000000140238090(sub_00000001400D03A0_Object* pObject);   // 0x0000000140238090
Registry_140244490* sub_0000000140244490();   // 0x0000000140244490
void sub_000000014006E4A0(char* pTarget, const void* pEvent);   // 0x000000014006E4A0

// 0x00000001400CDDF0
void sub_00000001400CDDF0(sub_00000001400D03A0_Object* pObject)
{
    if (pObject->nMode == 3) {
        pObject->nMode = 0;
        pObject->nTicks = (*pObject->ppInfo)->nIdleStage;
    } else {
        D2_ASSERT(pObject->nMode == 1);
        sub_0000000140237A30(pObject);
        pObject->nMode = 2;
        pObject->nTicks = (*pObject->ppInfo)->nActiveStage;
    }
    sub_00000001400CB3B0(pObject);
    sub_0000000140238090(pObject);
    char* pList = sub_0000000140244490()->tList;
    sub_00000001400D03A0_Object* pEntry = pObject;
    sub_000000014006E4A0(pList, &pEntry);
    if ((*pObject->ppInfo)->aFlags[pObject->nMode])
        pObject->dwFlags |= 2;
    else
        pObject->dwFlags &= ~2u;
}
