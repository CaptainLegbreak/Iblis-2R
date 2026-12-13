bool sub_0000000140A6B230(void* pStream, unsigned long long* pValue);   // 0x0000000140A6B230

struct CodedInput_14071CC20
{
    void* p0;
    const unsigned char* pBuffer;      // 0x08
    const unsigned char* pBufferEnd;   // 0x10
};

// Reads a varint-encoded bool.
// 0x000000014071CC20
bool sub_000000014071CC20(CodedInput_14071CC20* pInput, bool* pValue)
{
    unsigned long long nTemp;
    if (pInput->pBuffer < pInput->pBufferEnd && *pInput->pBuffer < 0x80)
    {
        nTemp = *pInput->pBuffer;
        ++pInput->pBuffer;
    }
    else if (!sub_0000000140A6B230(pInput, &nTemp))
        return false;
    *pValue = nTemp != 0;
    return true;
}
