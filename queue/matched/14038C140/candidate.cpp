#include "D2Assert.h"
struct D2QuestDataStrc { char unknown[0x11]; unsigned char bNotIntro; char gap; unsigned char fLastState; unsigned char fState; };
struct D2BitBufferStrc { unsigned char* pBuffer; };
// 0x000000014038C140
bool sub_000000014038C140(D2QuestDataStrc* pQuest, void* pUnused1, void* pUnused2, D2BitBufferStrc* pFlags, unsigned char* pStatus)
{
    *pStatus = 0;
    D2_ASSERT(pFlags);
    unsigned int nFlags = pFlags->pBuffer[0x4C];
    if (!(nFlags & 1))
    {
        unsigned char nFlags2 = pFlags->pBuffer[0x4D];
        if ((nFlags & 2) || (nFlags2 & 0x20))
            *pStatus = ((nFlags >> 4) & 1) | 4;
        else if (pQuest->bNotIntro)
        {
            if (nFlags2 & 0x40) *pStatus = 12;
            else if (pQuest->fState < 4) *pStatus = pQuest->fLastState;
        }
    }
    return true;
}
