struct Stream_1403266F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual int Underflow();                // 0x40

    void* p08;                              // 0x08
    unsigned char* pCur;                    // 0x10
    unsigned char* pEnd;                    // 0x18

    int GetChar()
    {
        if (pCur == pEnd)
            return Underflow();
        return *pCur++;
    }
};

// Reads up to nSize bytes from the stream into pBuffer; returns the number read.
// 0x00000001403266F0
unsigned long long sub_00000001403266F0(Stream_1403266F0* pStream, char* pBuffer, unsigned long long nSize)
{
    char* pOut = pBuffer;
    char* pEnd = pBuffer + nSize;
    while (pOut < pEnd)
    {
        int nChar = pStream->GetChar();
        if (nChar == -1)
            break;
        *pOut++ = (char)nChar;
    }
    return pOut - pBuffer;
}
