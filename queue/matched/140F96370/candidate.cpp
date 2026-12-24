typedef unsigned long long size_t;
extern "C" void* __cdecl memset(void* pDest, int nValue, size_t nSize);
#pragma intrinsic(memset)

// Strided array of records whose first dword is a value to clear.
struct Strided_140F96370
{
    unsigned char* pData;               // 0x00
    unsigned int nCount;                // 0x08
    unsigned int nStride;               // 0x0C
};

bool sub_0000000140F961C0(Strided_140F96370* pArray, void* pArg1, void* pArg2, void* pArg3, void* pArg4);   // 0x0000000140F961C0

// Runs the update; when it reports nothing done, zeroes the first dword of every record.
// 0x0000000140F96370
void sub_0000000140F96370(Strided_140F96370* pArray, void* pArg1, void* pArg2, void* pArg3, void* pArg4)
{
    if (sub_0000000140F961C0(pArray, pArg1, pArg2, pArg3, pArg4))
        return;
    if (!pArray->pData || !pArray->nCount)
        return;
    if (pArray->nStride != 4)
    {
        for (unsigned int i = 0; i < pArray->nCount; ++i)
            *reinterpret_cast<int*>(pArray->pData + i * pArray->nStride) = 0;
    }
    else
        memset(pArray->pData, 0, pArray->nCount * 4);
}
