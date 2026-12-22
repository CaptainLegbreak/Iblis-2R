#include "D2Assert.h"
struct sub_00000001400E7A30_Info
{
    char pad00[0x85];
    unsigned char aFlags[0xE9 - 0x85];      // 0x85, indexed by mode
    unsigned char nIdleStage;               // 0xE9
    unsigned char nStage;                   // 0xEA
    unsigned char nActiveStage;             // 0xEB
};

struct sub_00000001400E7A30_Object
{
    char pad00[0x0C];
    unsigned int nMode;                     // 0x0C
    sub_00000001400E7A30_Info** ppInfo;     // 0x10
    char pad18[0x5C - 0x18];
    int nTicks;                             // 0x5C
    char pad60[0x124 - 0x60];
    unsigned int dwFlags;                   // 0x124
};

struct Registry_14028B4C0
{
    char pad00[0x148];
    char tList[1];                          // 0x148
};

void sub_000000014027E980(sub_00000001400E7A30_Object* pObject);   // 0x000000014027E980
void sub_00000001400E2A20(sub_00000001400E7A30_Object* pObject);   // 0x00000001400E2A20
void sub_000000014027F030(sub_00000001400E7A30_Object* pObject);   // 0x000000014027F030
Registry_14028B4C0* sub_000000014028B4C0();   // 0x000000014028B4C0
void sub_00000001400780C0(char* pTarget, const void* pEvent);   // 0x00000001400780C0

// 0x00000001400E54A0
void sub_00000001400E54A0(sub_00000001400E7A30_Object* pObject)
{
    if (pObject->nMode == 3) {
        pObject->nMode = 0;
        pObject->nTicks = (*pObject->ppInfo)->nIdleStage;
    } else {
        D2_ASSERT(pObject->nMode == 1);
        sub_000000014027E980(pObject);
        pObject->nMode = 2;
        pObject->nTicks = (*pObject->ppInfo)->nActiveStage;
    }
    sub_00000001400E2A20(pObject);
    sub_000000014027F030(pObject);
    char* pList = sub_000000014028B4C0()->tList;
    sub_00000001400E7A30_Object* pEntry = pObject;
    sub_00000001400780C0(pList, &pEntry);
    if ((*pObject->ppInfo)->aFlags[pObject->nMode])
        pObject->dwFlags |= 2;
    else
        pObject->dwFlags &= ~2u;
}
