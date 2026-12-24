#include "D2Assert.h"
struct D2BitBufferStrc
{
    unsigned char* pBuffer;
};
bool sub_00000001403B1920(void* pGame, void* pUnit, int* pResult);   // 0x00000001403B1920

// Event 0xF4 handler: true at once when quest state bit 1 of record 10 is set, otherwise asks the checker.
// 0x00000001403B1B80
bool sub_00000001403B1B80(void* pGame, unsigned short nEvent, void* pUnit, D2BitBufferStrc* pQuestFlags)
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
    if (sub_00000001403B1920(pGame, pUnit, &nResult))
    {
        return true;
    }
    return false;
}
