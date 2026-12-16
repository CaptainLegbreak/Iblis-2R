struct CodedInput_14071CC20
{
    void* p0;
    const unsigned char* pBuffer;      // 0x08
    const unsigned char* pBufferEnd;   // 0x10
};

bool sub_0000000140A6B230(void* pStream, unsigned long long* pValue);   // 0x0000000140A6B230
const unsigned char* sub_0000000140A6AFF0(const unsigned char* pBuffer, unsigned long long* pValue);   // 0x0000000140A6AFF0

struct VarintPair
{
    unsigned long long first;
    bool second;
};

static inline VarintPair ReadVarint64Fallback(CodedInput_14071CC20* pInput)
{
    if (static_cast<int>(pInput->pBufferEnd - pInput->pBuffer) >= 10 ||
        (pInput->pBufferEnd > pInput->pBuffer && !(pInput->pBufferEnd[-1] & 0x80)))
    {
        unsigned long long temp;
        const unsigned char* pNext = sub_0000000140A6AFF0(pInput->pBuffer, &temp);
        if (!pNext)
            return { 0, false };
        pInput->pBuffer = pNext;
        return { temp, true };
    }
    else
    {
        unsigned long long temp;
        bool res = sub_0000000140A6B230(pInput, &temp);
        return { temp, res };
    }
}

// 0x000000014071FC60
bool sub_000000014071FC60(CodedInput_14071CC20* pInput, unsigned int* pValue)
{
    if (pInput->pBuffer < pInput->pBufferEnd && *pInput->pBuffer < 0x80)
    {
        *pValue = *pInput->pBuffer;
        ++pInput->pBuffer;
        return true;
    }
    VarintPair p = ReadVarint64Fallback(pInput);
    if (!p.second)
        return false;
    *pValue = static_cast<unsigned int>(p.first);
    return true;
}
