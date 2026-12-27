#include "D2Assert.h"

struct ObjectRecord_1400CCD60
{
    char unk0x00[0x85];
    unsigned char abLit[8];                 // 0x85  per mode
    char unk0x8D[0x43];
    unsigned char anLight[8];               // 0xD0  per mode
    char unk0xD8[0x21];
    unsigned char bDayLight;                // 0xF9
    char unk0xFA[0x2A];
    unsigned char nRed;                     // 0x124
    unsigned char nGreen;                   // 0x125
    unsigned char nBlue;                    // 0x126
};

struct sub_00000001400D03A0_Object_1400CCD60
{
    char unk0x00[0x0C];
    unsigned int nMode;                     // 0x0C
    ObjectRecord_1400CCD60** ppRecord;      // 0x10
    char unk0x18[0x10C];
    unsigned int dwFlagEx;                  // 0x124
};

struct Environment_1400CCD60
{
    char unk0x00[4];
    int nPeriodOfDay;                       // 0x04
};

struct Holder_1401F80B0
{
    void* pUnk0x00;
    Environment_1400CCD60* pEnvironment;    // 0x08
};
extern Holder_1401F80B0* g_0000000141C790A8;   // 0x0000000141C790A8

void sub_00000001400CB3B0(sub_00000001400D03A0_Object_1400CCD60* pObject);   // 0x00000001400CB3B0
// iblis: differs the parameters the caller really passes, and types of this unit
void UNITS_SetAnimStartFrame(sub_00000001400D03A0_Object_1400CCD60* pObject);   // 0x0000000140238090
// iblis: differs the parameters the caller really passes, and types of this unit
struct Registry_140244490;
Registry_140244490* Events();   // 0x0000000140244490
void Notify(char* pTarget, const void* pEvent);   // 0x000000014006E4A0
void sub_00000001400CCCA0(sub_00000001400D03A0_Object_1400CCD60* pObject, unsigned short nSize, unsigned char nRed, unsigned char nGreen, unsigned char nBlue);   // 0x00000001400CCCA0
// iblis: differs the parameters the caller really passes, and types of this unit

inline int ENVIRONMENT_GetPeriodOfDay(const Holder_1401F80B0* pHolder)
{
    D2_ASSERT(pHolder);
    if (pHolder->pEnvironment)
        return pHolder->pEnvironment->nPeriodOfDay;
    return 0;
}

__forceinline void UNITS_SetAnimStart(sub_00000001400D03A0_Object_1400CCD60* pObject)
{
    UNITS_SetAnimStartFrame(pObject);
    char* pList = ((char*)Events()) + 0x148;
    sub_00000001400D03A0_Object_1400CCD60* pEntry = pObject;
    Notify(pList, &pEntry);
}

inline void UNITS_SetLit(sub_00000001400D03A0_Object_1400CCD60* pObject, int bSet)
{
    if (bSet)
        pObject->dwFlagEx |= 2;
    else
        pObject->dwFlagEx &= ~2u;
}

// Lights or puts out an object that follows the time of day.
// 0x00000001400CCD60
int sub_00000001400CCD60(sub_00000001400D03A0_Object_1400CCD60* pObject, int bKeepMode)
{
    ObjectRecord_1400CCD60* pRecord = *pObject->ppRecord;
    if (!pRecord->bDayLight)
        return 0;
    switch (ENVIRONMENT_GetPeriodOfDay(g_0000000141C790A8))
    {
    case 0:
        if (pObject->nMode == 2 || pObject->nMode == 1)
        {
            pObject->nMode = 0;
            if (!bKeepMode)
                sub_00000001400CB3B0(pObject);
            UNITS_SetAnimStart(pObject);
            sub_00000001400CCCA0(pObject, pRecord->anLight[pObject->nMode], pRecord->nRed, pRecord->nGreen, pRecord->nBlue);
            UNITS_SetLit(pObject, pRecord->abLit[pObject->nMode]);
            return 1;
        }
        break;
    case 1:
    case 2:
    case 3:
        {
        unsigned int nMode = pObject->nMode;
        if (nMode == 0)
        {
            pObject->nMode = 1;
            if (!bKeepMode)
                sub_00000001400CB3B0(pObject);
            UNITS_SetAnimStart(pObject);
            nMode = pObject->nMode;
            UNITS_SetLit(pObject, pRecord->abLit[pObject->nMode]);
        }
        sub_00000001400CCCA0(pObject, pRecord->anLight[nMode], pRecord->nRed, pRecord->nGreen, pRecord->nBlue);
        }
        return 1;
    default:
        D2_ASSERT(false);
    }
    return 0;
}
