// Creates the codec's working state on first use: a zeroed 0x570-byte block aligned to 16 (the raw allocation kept
// just below it), seeded with the stream's flags, a block size of 16 and the caller's 12-byte parameters, which
// from then on are read from the state's own copy. Returns 2 when the allocation fails, else 0.
#include <string.h>

void sub_0000000141585E48();   // 0x0000000141585E48
// iblis: differs the CRT malloc takes the size and returns the block

inline void* AlignedAlloc_140E36560(unsigned long long nSize)
{
    void* pRaw = ((void* (*)(unsigned long long))sub_0000000141585E48)(nSize + 0x17);
    if (!pRaw)
        return nullptr;
    void* pAligned = (void*)(((unsigned long long)pRaw + 0x17) & ~0xFull);
    ((void**)pAligned)[-1] = pRaw;
    return pAligned;
}

struct Params_140E36560
{
    unsigned int nMode;                     // 0x00
    unsigned int n04;                       // 0x04
    unsigned int n08;                       // 0x08
};

struct State_140E36560
{
    char _unk0x000[8];
    unsigned int nFlags;                    // 0x008
    char _unk0x00C[0xD8 - 0x0C];
    Params_140E36560 tParams;               // 0x0D8
    unsigned int nBlockSize;                // 0x0E4
    char _unk0x0E8[0x1A4 - 0xE8];
    unsigned int n1A4;                      // 0x1A4
    char _unk0x1A8[0x1B8 - 0x1A8];
    unsigned int bMultiMode;                // 0x1B8
    char _unk0x1BC[0x570 - 0x1BC];
};

struct Stream_140E36560
{
    char _unk0x00[0x20];
    unsigned int nFlags;                    // 0x20
    char _unk0x24[4];
    Params_140E36560* pParams;              // 0x28
    State_140E36560* pState;                // 0x30
};

// 0x0000000140E36560
int sub_0000000140E36560(Stream_140E36560* pStream)
{
    if (!pStream->pState)
    {
        State_140E36560* pState = (State_140E36560*)AlignedAlloc_140E36560(sizeof(State_140E36560));
        if (!pState)
            goto fail;
        {
        memset(pState, 0, 0xE4);
        memset(pState->_unk0x0E8, 0, 0xBC);
        memset(pState->_unk0x1A8, 0, 0x3C8);
        pStream->pState = pState;
        pState->nFlags = pStream->nFlags;
        Params_140E36560* pParams = pStream->pParams;
        pState->nBlockSize = 16;
        pState->n1A4 = 0;
        if (pParams && pParams->nMode > 1 && (pStream->nFlags & 0x80000))
            pState->bMultiMode = 1;
        else
            pState->bMultiMode = 0;
        if (pParams)
        {
            pState->tParams = *pParams;
            pStream->pParams = &pState->tParams;
        }
        }
    }
    return 0;
fail:
    return 2;
}
