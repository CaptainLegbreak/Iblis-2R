struct Stream_1413AFFA0
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual unsigned short Underflow();
    virtual unsigned short Uflow();
    void* pUnknown08;
    unsigned short* pNext; // 0x10
    unsigned short* pEnd;  // 0x18
};

// Reads up to nCount wide characters into pBuffer, stopping at end of stream (0xFFFF);
// returns how many were read.
// 0x00000001413AFFA0
long long sub_00000001413AFFA0(Stream_1413AFFA0* pStream, unsigned short* pBuffer, long long nCount)
{ unsigned short* k_pBuffer = pBuffer;
    unsigned short*& pOut = *(unsigned short**)&pBuffer; pOut = k_pBuffer;
    unsigned short* pLast = k_pBuffer + nCount;
    while (pOut < pLast)
    {
        unsigned short ch = pStream->pNext == pStream->pEnd ? pStream->Uflow() : *pStream->pNext++;
        if (ch == 0xFFFF)
            break;
        *pOut++ = ch;
    }
    return pOut - k_pBuffer;
}
