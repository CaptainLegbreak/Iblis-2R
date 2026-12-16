extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
void sub_00000001413BF2C0(void* pObject);   // 0x00000001413BF2C0

struct Buffer_1413BFB70
{
    void* p00;                              // 0x00
    char* pText;                            // 0x08
    unsigned long long nLength;             // 0x10
    char pad18[0x18];
    unsigned int nFlags;                    // 0x30
    void* pFirst;                           // 0x38
    void* pSecond;                          // 0x40
};

// Releases the owned objects the flags mark, then empties the text.
// 0x00000001413BFB70
void sub_00000001413BFB70(Buffer_1413BFB70* pBuffer)
{
    unsigned int nBits = pBuffer->nFlags;
    if (nBits & 3)
    {
        if ((nBits & 1) && pBuffer->pFirst)
        {
            sub_00000001413BF2C0(pBuffer->pFirst);
            nBits = pBuffer->nFlags;
        }
        if (static_cast<bool>((nBits >> 1) & 1) && pBuffer->pSecond)
        {
            sub_00000001413BF2C0(pBuffer->pSecond);
        }
    }
    memset(&pBuffer->nFlags, 0, sizeof(pBuffer->nFlags));
    pBuffer->pText[0] = 0;
    pBuffer->nLength = 0;
}
