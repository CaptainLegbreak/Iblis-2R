extern "C" void* memcpy(void* pDst, const void* pSrc, unsigned long long nSize);

struct Buffer_1412C7FA0
{
    char pad_0000[0x200];           // 0x000
    char* pText;                    // 0x200
    unsigned long long nLength;     // 0x208
};

// 0x00000001412C7FA0
unsigned long long sub_00000001412C7FA0(Buffer_1412C7FA0* pBuffer, char* pDst, unsigned long long nDstSize)
{
    unsigned long long nLength = pBuffer->nLength;
    if (nLength && pDst && nLength + 1 <= nDstSize)
    {
        memcpy(pDst, pBuffer->pText, nLength + 1);
        return pBuffer->nLength + 1;
    }
    return 0;
}
