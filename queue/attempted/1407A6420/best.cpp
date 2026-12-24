struct Buffer_00000001407A6530
{
    void* pData;
    unsigned int nSize;
    unsigned int nCapacity;
};
bool sub_00000001407A6530(Buffer_00000001407A6530* pBuffer, unsigned int nCapacity);   // 0x00000001407A6530

extern const unsigned char g_0000000141CF8920[256];   // 0x0000000141CF8920

struct Writer_1407A6420
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2();
    virtual void Slot3(); virtual void Slot4(); virtual void Slot5();
    virtual void Slot6(); virtual void Slot7(); virtual void Slot8();
    virtual void Write(const char* pData, unsigned int nSize);   // slot 9
};

struct String_1407A6420
{
    const unsigned char* pData;
    unsigned int nLength;
};

inline bool EnsureSize_1407A6420(Buffer_00000001407A6530* pBuffer, unsigned int nSize)
{
    if (pBuffer->nSize < nSize)
    {
        if (!pBuffer->nCapacity)
        {
            if (!sub_00000001407A6530(pBuffer, nSize))
                return false;
        }
        else if (nSize > pBuffer->nCapacity)
        {
            unsigned int nCapacity = nSize + 8 + (nSize >> 1);
            if (nCapacity < nSize || !sub_00000001407A6530(pBuffer, nCapacity))
                return false;
        }
        pBuffer->nSize = nSize;
    }
    return true;
}

// Writes the string in double quotes, escaping each character the table names with a backslash.
// 0x00000001407A6420
bool sub_00000001407A6420(const String_1407A6420* pString, Writer_1407A6420* pWriter, Buffer_00000001407A6530* pBuffer)
{
    if (!EnsureSize_1407A6420(pBuffer, pString->nLength * 2 + 3))
        return false;
    char* pData = (char*)pBuffer->pData;
    pData[0] = '"';
    unsigned int nSize;
    if (!pString->nLength)
    {
        ((char*)pBuffer->pData)[1] = '"';
        nSize = 2;
    }
    else
    {
        const unsigned char* pIn = pString->pData;
        const unsigned char* pEnd = pIn + pString->nLength;
        char* pStart = (char*)pBuffer->pData + 1;
        char* pOut = pStart;
        while (pIn < pEnd)
        {
            unsigned char nChar = *pIn++;
            unsigned char nEscape = g_0000000141CF8920[nChar];
            char* pLast = pOut;
            if (!nEscape)
            {
                *pOut = nChar;
            }
            else
            {
                pLast = pOut + 1;
                *pOut = '\\';
                *pLast = nEscape;
            }
            pOut = pLast + 1;
        }
        *pOut = 0;
        unsigned int nLength = (unsigned int)(pOut - pStart);
        ((char*)pBuffer->pData)[nLength + 1] = '"';
        nSize = nLength + 2;
    }
    const char* pText = (const char*)pBuffer->pData;
    if (nSize)
        pWriter->Write(pText, nSize);
    return true;
}
