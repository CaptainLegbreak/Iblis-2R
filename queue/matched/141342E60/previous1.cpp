// 0x0000000141342E60  builds a string from a pair of stream-buffer iterators: appends one character at a time
// (peeking with the buffer's underflow, advancing with its uflow) until the two iterators compare equal.

struct StreamBuf_141342E60
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual int Underflow();                // +0x38
    virtual int Uflow();                    // +0x40

    char* pBufferStart;                     // 0x08
    char* pNext;                            // 0x10
    char* pEnd;                             // 0x18

    int GetC()
    {
        return pNext == pEnd ? Underflow() : (unsigned char)*pNext;
    }
    void BumpC()
    {
        if (pNext == pEnd)
            Uflow();
        else
            ++pNext;
    }
};

struct StreamBufIterator_141342E60
{
    StreamBuf_141342E60* pBuffer;

    int AtEnd() const
    {
        return !pBuffer || pBuffer->GetC() == -1;
    }
    bool operator==(const StreamBufIterator_141342E60& tRight) const
    {
        return AtEnd() == tRight.AtEnd();
    }
    char operator*() const
    {
        return (char)pBuffer->GetC();
    }
    StreamBufIterator_141342E60& operator++()
    {
        pBuffer->BumpC();
        return *this;
    }
};

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    void Append(char cChar);
};

void sub_000000014005CEC0(String_140035890* pString, unsigned long long nLength);   // 0x000000014005CEC0

inline void String_140035890::Append(char cChar)
{
    unsigned long long nNewSize = nSize + 1;
    sub_000000014005CEC0(this, nNewSize);
    pData[nSize] = cChar;
    pData[nNewSize] = 0;
    nSize = nNewSize;
}

// 0x0000000141342E60
String_140035890* sub_0000000141342E60(String_140035890* pString, StreamBufIterator_141342E60* pFirst, StreamBufIterator_141342E60* pLast)
{
    StreamBufIterator_141342E60 tLast = *pLast;
    StreamBufIterator_141342E60 tFirst = *pFirst;
    pString->nSize = 0;
    pString->pData = pString->aBuffer;
    pString->nSize = 0;
    pString->nCapacity = 0x800000000000000F;
    pString->pData[0] = 0;
    for (; !(tFirst == tLast); ++tFirst)
        pString->Append(*tFirst);
    return pString;
}
