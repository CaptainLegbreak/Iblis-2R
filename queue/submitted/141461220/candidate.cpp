// Wipes and frees a word buffer, then clears its pointers.
extern "C" void __stosb(unsigned char* pDest, unsigned char nData, unsigned long long nCount);
#pragma intrinsic(__stosb)

void sub_000000014157AA04(void* p);   // 0x000000014157AA04
// iblis: differs the buffer pointer is passed in rcx and freed, so the call takes it

struct WordBuffer_141461220
{
    unsigned int* pBegin;
    unsigned int* pEnd;
    unsigned int* pCapacity;
};

// 0x0000000141461220
void sub_0000000141461220(WordBuffer_141461220* pBuffer)
{
    unsigned int* pBegin = pBuffer->pBegin;
    if (pBegin)
    {
        __stosb((unsigned char*)pBegin, 0, (pBuffer->pCapacity - pBegin) * sizeof(unsigned int));
        sub_000000014157AA04(pBegin);
        pBuffer->pBegin = nullptr;
        pBuffer->pEnd = nullptr;
        pBuffer->pCapacity = nullptr;
    }
}
