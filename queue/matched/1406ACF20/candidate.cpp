bool sub_00000001409F1520(void* pStream, unsigned long long* pValue);   // 0x00000001409F1520

struct CodedInput_1406ACF20
{
    void* p0;
    const unsigned char* pBuffer;      // 0x08
    const unsigned char* pBufferEnd;   // 0x10
};

// Reads a varint-encoded bool.
// 0x00000001406ACF20
bool sub_00000001406ACF20(CodedInput_1406ACF20* pInput, bool* pValue)
{
    unsigned long long nTemp;
    if (pInput->pBuffer < pInput->pBufferEnd && *pInput->pBuffer < 0x80)
    {
        nTemp = *pInput->pBuffer;
        ++pInput->pBuffer;
    }
    else if (!sub_00000001409F1520(pInput, &nTemp))
        return false;
    *pValue = nTemp != 0;
    return true;
}
