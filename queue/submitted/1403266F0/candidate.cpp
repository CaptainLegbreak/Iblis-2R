struct Stream_1403266F0
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual int Underflow();
    virtual int Uflow();
    void* pUnknown08;
    unsigned char* pNext; // 0x10
    unsigned char* pEnd;  // 0x18
};

inline int ToInt_1403266F0(const unsigned char& ch)
{
    return ch;
}
inline int ReadByte_1403266F0(Stream_1403266F0* pStream)
{
    if (pStream->pNext == pStream->pEnd)
        return pStream->Uflow();
    unsigned char ch = *pStream->pNext;
    ++pStream->pNext;
    return ch;
}

// Reads up to nCount bytes into pBuffer, stopping at end of stream (-1);
// returns how many were read.
// 0x00000001403266F0
long long sub_00000001403266F0(Stream_1403266F0* pStream, unsigned char* pBuffer, long long nCount)
{ unsigned char* k_pBuffer = pBuffer;
    unsigned char*& pOut = *(unsigned char**)&pBuffer; pOut = k_pBuffer;
    unsigned char* pLast = k_pBuffer + nCount;
    while (pOut < pLast)
    {
        int ch = ReadByte_1403266F0(pStream);
        if (ch == -1)
            break;
        *pOut++ = (unsigned char)ch;
    }
    return pOut - k_pBuffer;
}
