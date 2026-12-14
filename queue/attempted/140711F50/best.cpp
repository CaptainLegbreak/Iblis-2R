struct Stream_140711F50
{
    void* pInput;
    const unsigned char* pBuffer;
    const unsigned char* pBufferEnd;
};

extern "C" bool sub_0000000140A6B230(Stream_140711F50* pThis, unsigned int* pValue);
extern "C" const unsigned char* sub_0000000140A6AFF0(const unsigned char* pBuffer, unsigned int* pValue);

// 0x0000000140711F50
bool sub_0000000140711F50(Stream_140711F50* pThis, unsigned int* pValue)
{
    const unsigned char* pPos = pThis->pBuffer;
    if (pPos < pThis->pBufferEnd && *pPos < 0x80)
    {
        *pValue = *pPos;
        ++pThis->pBuffer;
        return true;
    }
    if ((int)pThis->pBufferEnd - (int)pPos < 10 && !(pThis->pBufferEnd > pPos && (signed char)pThis->pBufferEnd[-1] < 0))
    {
        unsigned int nTemp;
        if (!sub_0000000140A6B230(pThis, &nTemp))
            return false;
        *pValue = nTemp;
        return true;
    }
    const unsigned char* pEnd = sub_0000000140A6AFF0(pPos, pValue);
    if (!pEnd)
        return false;
    pThis->pBuffer = pEnd;
    return true;
}
