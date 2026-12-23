#include "D2Assert.h"
struct EventData_1400FC380 { unsigned char pad[6]; unsigned char nType, nIndex; unsigned short nX, nY; };
struct Point_1400FC380 { unsigned short nX, nY; };
struct Data_1400FC380 { unsigned long long nType; Point_1400FC380* pPoint; int aUnknown10[10]; };
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
// iblis: differs this unit's own view of the types; same registers and sizes
void* sub_0000000140073B10(unsigned int nIndex); // 0x0000000140073B10
// iblis: differs this unit's own view of the types; same registers and sizes
void sub_00000001400CCE90(int nIndex, void* pContext, Data_1400FC380* pData, int nCount, int nFlags); // 0x00000001400CCE90
// iblis: differs this unit's own view of the types; same registers and sizes
// Forwards an input event's type and position to the entry named by its index, unless the context is the local player's.
// 0x00000001400FC380
void sub_00000001400FC380(void* pContext, const EventData_1400FC380* pEvent)
{
    if (pContext == sub_0000000140073B10((*(unsigned int*)&g_PlayerIndex)))
        return;
    D2_ASSERT(pContext);
    Point_1400FC380 tPoint;
    tPoint.nX = pEvent->nX;
    tPoint.nY = pEvent->nY;
    Data_1400FC380 tData;
    for (int i = 0; i < 10; ++i)
        tData.aUnknown10[i] = 0;
    tData.nType = (unsigned long long)pEvent->nType >> 1;
    tData.pPoint = &tPoint;
    sub_00000001400CCE90(pEvent->nIndex, pContext, &tData, 1, 0);
}
