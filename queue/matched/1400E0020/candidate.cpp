#include "D2Assert.h"
struct EventData_1400E0020 { unsigned char pad[6]; unsigned char nType, nIndex; unsigned short nX, nY; };
struct Point_1400E0020 { unsigned short nX, nY; };
struct Data_1400E0020 { unsigned long long nType; Point_1400E0020* pPoint; int aUnknown10[10]; };
extern int g_PlayerIndex;   // 0x0000000141DD2314
void* sub_000000014006B290(unsigned int nIndex); // 0x000000014006B290
// iblis: differs this unit's own view of the types; same registers and sizes
void sub_00000001400B5960(int nIndex, void* pContext, Data_1400E0020* pData, int nCount, int nFlags); // 0x00000001400B5960
// iblis: differs this unit's own view of the types; same registers and sizes
// Forwards an input event's type and position to the entry named by its index, unless the context is the local player's.
// 0x00000001400E0020
void sub_00000001400E0020(void* pContext, const EventData_1400E0020* pEvent)
{
    if (pContext == sub_000000014006B290((*(unsigned int*)&g_PlayerIndex)))
        return;
    D2_ASSERT(pContext);
    Point_1400E0020 tPoint;
    tPoint.nX = pEvent->nX;
    tPoint.nY = pEvent->nY;
    Data_1400E0020 tData;
    for (int i = 0; i < 10; ++i)
        tData.aUnknown10[i] = 0;
    tData.nType = (unsigned long long)pEvent->nType >> 1;
    tData.pPoint = &tPoint;
    sub_00000001400B5960(pEvent->nIndex, pContext, &tData, 1, 0);
}
