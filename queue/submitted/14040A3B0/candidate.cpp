#include "D2Assert.h"
struct D2BitBufferStrc
{
    unsigned char* pBuffer;
};
bool sub_000000014040A150(void* pGame, void* pUnit, int* pResult);   // 0x000000014040A150

// Event 0xF4 handler: true at once when quest state bit 1 of record 10 is set, otherwise asks the checker.
// 0x000000014040A3B0
bool sub_000000014040A3B0(void* pGame, unsigned short nEvent, void* pUnit, D2BitBufferStrc* pQuestFlags)
{
    if (nEvent != 0xF4)
    {
        return false;
    }
    D2_ASSERT(pQuestFlags);
    if (pQuestFlags->pBuffer[0x14] & 2)
    {
        return true;
    }
    int nResult;
    if (sub_000000014040A150(pGame, pUnit, &nResult))
    {
        return true;
    }
    return false;
}
