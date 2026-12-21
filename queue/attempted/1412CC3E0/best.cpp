extern "C" void* __cdecl memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma function(memcpy)

void* sub_0000000141585E48(long long nSize);   // 0x0000000141585E48
void sub_000000014157AA04(void* pData);   // 0x000000014157AA04

struct Buffer_1412CC3E0
{
    char aPad00[0x20];
    char* pData;                    // 0x20
    char aPad28[0x18];
    long long nOffset;              // 0x40
    char aPad48[0x24];
    int nCapacity;                  // 0x6C
};

// 0x00000001412CC3E0
int sub_00000001412CC3E0(Buffer_1412CC3E0* pBuffer)
{
    int nOld = pBuffer->nCapacity;
    int nNew = nOld + nOld;
    if (nNew > 0x64000)
        nNew = 0x64000;
    if (nOld >= 0x64000 || nNew - nOld < 0x64)
        return 0x48;
    char* pNew = (char*)sub_0000000141585E48((long long)nNew);
    if (pNew == nullptr)
        return 0x15;
    memcpy(pNew, pBuffer->pData, pBuffer->nCapacity);
    pBuffer->nOffset += (long long)(pNew - pBuffer->pData);
    if (pBuffer->nCapacity > 0x1000)
        sub_000000014157AA04(pBuffer->pData);
    pBuffer->pData = pNew;
    pBuffer->nCapacity = nNew;
    return 0;
}
