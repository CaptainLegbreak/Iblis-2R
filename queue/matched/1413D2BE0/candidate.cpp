// Wipes and frees a word buffer, then clears its pointers.
extern "C" void __stosb(unsigned char* pDest, unsigned char nData, unsigned long long nCount);
#pragma intrinsic(__stosb)

void sub_00000001414E8158(void* p);   // 0x00000001414E8158
// iblis: differs the buffer pointer is passed in rcx and freed, so the call takes it

struct WordBuffer_1413D2BE0
{
    unsigned int* pBegin;
    unsigned int* pEnd;
    unsigned int* pCapacity;
};

// 0x00000001413D2BE0
void sub_00000001413D2BE0(WordBuffer_1413D2BE0* pBuffer)
{
    unsigned int* pBegin = pBuffer->pBegin;
    if (pBegin)
    {
        __stosb((unsigned char*)pBegin, 0, (pBuffer->pCapacity - pBegin) * sizeof(unsigned int));
        sub_00000001414E8158(pBegin);
        pBuffer->pBegin = nullptr;
        pBuffer->pEnd = nullptr;
        pBuffer->pCapacity = nullptr;
    }
}
