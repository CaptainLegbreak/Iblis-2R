// Reads one varint value plus any further values with the same tag that already fit in the reserved space of a
// repeated 64-bit field.
bool sub_0000000140A6B230(void* pStream, unsigned long long* pValue);   // 0x0000000140A6B230

struct CodedInput_141191DE0
{
    void* p0;
    const unsigned char* pBuffer;      // 0x08
    const unsigned char* pBufferEnd;   // 0x10

    bool ReadVarint64(unsigned long long* pValue)
    {
        if (pBuffer < pBufferEnd && *pBuffer < 0x80)
        {
            *pValue = *pBuffer;
            ++pBuffer;
            return true;
        }
        return sub_0000000140A6B230(this, pValue);
    }

    bool ExpectTag(unsigned int nExpected)
    {
        if (nExpected < (1 << 7))
        {
            if (pBuffer < pBufferEnd && pBuffer[0] == nExpected)
            {
                ++pBuffer;
                return true;
            }
            return false;
        }
        else if (nExpected < (1 << 14))
        {
            if ((int)(pBufferEnd - pBuffer) >= 2 && pBuffer[0] == (unsigned char)(nExpected | 0x80) && pBuffer[1] == (unsigned char)(nExpected >> 7))
            {
                pBuffer += 2;
                return true;
            }
            return false;
        }
        return false;
    }
};

struct RepeatedU64_141191DE0
{
    unsigned long long* pElements;     // 0x00
    int nCurrentSize;                  // 0x08
    int nTotalSize;                    // 0x0C

    void Reserve(int nNewSize);   // 0x0000000140A7B6B0

    void Add(const unsigned long long& nValue)
    {
        if (nCurrentSize == nTotalSize)
            Reserve(nTotalSize + 1);
        pElements[nCurrentSize++] = nValue;
    }

    void AddAlreadyReserved(const unsigned long long& nValue)
    {
        pElements[nCurrentSize++] = nValue;
    }
};

// 0x0000000141191DE0
bool sub_0000000141191DE0(int nTagSize, unsigned int nTag, CodedInput_141191DE0* pInput, RepeatedU64_141191DE0* pValues)
{
    unsigned long long nValue;
    if (!pInput->ReadVarint64(&nValue))
        return false;
    pValues->Add(nValue);
    int nReserved = pValues->nTotalSize - pValues->nCurrentSize;
    while (nReserved > 0 && pInput->ExpectTag(nTag))
    {
        if (!pInput->ReadVarint64(&nValue))
            return false;
        pValues->AddAlreadyReserved(nValue);
        nReserved--;
    }
    return true;
}
