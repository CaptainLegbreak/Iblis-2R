#include <cstring>

struct State_140E35A40
{
    unsigned short nMode;                   // 0x00
    unsigned short nStep;                   // 0x02
    unsigned short nLowLimit;               // 0x04
    unsigned short nCount;                  // 0x06
    unsigned short nHighLimit;              // 0x08
    char aUnk0A[0x4];
    unsigned short nSize;                   // 0x0E
    unsigned short* pEnd;                   // 0x10
    unsigned short* pTable;                 // 0x18
    char aUnk20[0x8];
    unsigned long long nUnk28;              // 0x28
    char aUnk30[0x28];
    unsigned int aMasks[3];                 // 0x58
    char aUnk64[0x4];
    unsigned short aData[1];                // 0x68
};

// Clears a state block in place and sets up its tables and limits from the two sizes; returns the block.
// 0x0000000140E35A40
State_140E35A40* sub_0000000140E35A40(State_140E35A40* pState, int nUnused, unsigned int nLevel, unsigned int nSize)
{
    if (pState)
    {
        memset(pState, 0, ((nSize + 5) & ~3u) * 6 + 0x68);
        unsigned long long nRounded = (unsigned long long)(nSize + 5) & ~3u;
        pState->nUnk28 = 0;
        pState->nSize = (unsigned short)nSize;
        pState->pTable = pState->aData + nRounded;
        pState->pEnd = pState->pTable + nRounded;
        pState->nMode = 4;
        pState->aMasks[0] = 0xC0008000;
        pState->aMasks[1] = 0xC000C000;
        pState->aMasks[2] = 0xC000C000;
        *pState->pTable = 4;
        pState->nStep = 8;
        pState->nCount = 4;
        unsigned int nHigh = nLevel << 5;
        if (nHigh < 0x100)
            nHigh = 0x100;
        else if (nHigh > 0x3B38)
            nHigh = 0x3B38;
        pState->nHighLimit = (unsigned short)nHigh;
        unsigned int nLow = nLevel * 2;
        if (nLow < 0x80)
            nLow = 0x80;
        else
        {
            unsigned int nMax = (pState->nHighLimit >> 1) - 0x20;
            if (nLow >= nMax)
                nLow = ((pState->nHighLimit >> 1) - 0x20);
        }
        pState->nLowLimit = (unsigned short)nLow;
    }
    return pState;
}
