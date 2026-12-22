#include <cstring>

struct HashState_140BCBBD0
{
    unsigned long long nBits;        // +0x00
    unsigned long long aUnk08[2];    // +0x08
    unsigned int nBuffered;          // +0x18
    unsigned char aBlock[64];        // +0x1C
};

void sub_0000000140BCB960(HashState_140BCBBD0* pState, const unsigned char* pBlock);   // 0x0000000140BCB960

// Feeds bytes into a 64-byte block hash: whole blocks go straight to the transform, the rest is buffered
// (0x140BCBBD0, inlined here).
__forceinline void HashUpdate_1404DF6E0(HashState_140BCBBD0* pState, const unsigned char* pData, unsigned long long nSize)
{
    while (nSize)
    {
        if (pState->nBuffered == 0 && nSize >= 64)
        {
            sub_0000000140BCB960(pState, pData);
            pState->nBits += 512;
            pData += 64;
            nSize -= 64;
        }
        else
        {
            unsigned int nRoom = 64 - pState->nBuffered;
            unsigned long long nTake = (unsigned int)(nRoom > nSize ? nSize : nRoom);
            memcpy(pState->aBlock + pState->nBuffered, pData, nTake);
            pState->nBuffered += (unsigned int)nTake;
            pData += nTake;
            nSize -= nTake;
            if (pState->nBuffered == 64)
            {
                sub_0000000140BCB960(pState, pState->aBlock);
                pState->nBits += 512;
                pState->nBuffered = 0;
            }
        }
    }
}

// Feeds the eight bytes of a value into the hash.
// 0x00000001404DF6E0
void sub_00000001404DF6E0(HashState_140BCBBD0* pState, const unsigned long long& nValue)
{
    HashUpdate_1404DF6E0(pState, (const unsigned char*)&nValue, sizeof(nValue));
}
