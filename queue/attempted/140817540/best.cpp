struct Buffer_0000000140817650
{
    void* pData;
    unsigned int nSize;
    unsigned int nCapacity;
};
bool sub_0000000140817650(Buffer_0000000140817650* pBuffer, unsigned int nCapacity);   // 0x0000000140817650

extern const unsigned char g_0000000141DE7B30[256];   // 0x0000000141DE7B30

struct Writer_140817540
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2();
    virtual void Slot3(); virtual void Slot4(); virtual void Slot5();
    virtual void Slot6(); virtual void Slot7(); virtual void Slot8();
    virtual void Write(const char* pData, unsigned int nSize);   // slot 9
};

struct String_140817540
{
    const unsigned char* pData;
    unsigned int nLength;
};

inline bool EnsureSize_140817540(Buffer_0000000140817650* pBuffer, unsigned int nSize)
{
    if (pBuffer->nSize < nSize)
    {
        if (!pBuffer->nCapacity)
        {
            if (!sub_0000000140817650(pBuffer, nSize))
                return false;
        }
        else if (nSize > pBuffer->nCapacity)
        {
            unsigned int nCapacity = nSize + 8 + (nSize >> 1);
            if (nCapacity < nSize || !sub_0000000140817650(pBuffer, nCapacity))
                return false;
        }
        pBuffer->nSize = nSize;
    }
    return true;
}

// Writes the string in double quotes, escaping each character the table names with a backslash.
// 0x0000000140817540
bool sub_0000000140817540(const String_140817540* pString, Writer_140817540* pWriter, Buffer_0000000140817650* pBuffer)
{
    if (!EnsureSize_140817540(pBuffer, pString->nLength * 2 + 3))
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
            unsigned char nEscape = g_0000000141DE7B30[nChar];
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
