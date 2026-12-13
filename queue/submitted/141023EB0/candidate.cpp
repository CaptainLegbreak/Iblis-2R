extern "C" void* memset(void* pDest, int nValue, unsigned long long nCount);
#pragma intrinsic(memset)

struct Value_141023EB0
{
    int nFirst;
    int nSecond;
    Value_141023EB0() : nFirst(0), nSecond(0) {}
};

struct Array_141023EB0
{
    unsigned char* pData;      // 0x00
    unsigned int nCount;       // 0x08
    unsigned int nStride;      // 0x0C
};

// Clears every element of a strided array.
// 0x0000000141023EB0
void sub_0000000141023EB0(Array_141023EB0* pArray)
{
    if (!pArray->pData || !pArray->nCount)
        return;
    if (pArray->nStride != sizeof(Value_141023EB0))
    {
        for (unsigned int i = 0; i < pArray->nCount; ++i)
            *reinterpret_cast<Value_141023EB0*>(pArray->pData + i * pArray->nStride) = Value_141023EB0();
    }
    else
        memset(pArray->pData, 0, pArray->nCount * 8u);
}
