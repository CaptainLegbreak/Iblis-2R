struct sub_0000000140326C60_Buffer
{
    virtual void Unk00() = 0;
    virtual void Unk08() = 0;
    virtual void Unk10() = 0;
    virtual void Unk18() = 0;
    virtual void Unk20() = 0;
    virtual void Unk28() = 0;
    virtual void Unk30() = 0;
    virtual void Unk38() = 0;
    virtual void Unk40() = 0;
    virtual void Unk48() = 0;
    virtual long long Write(const char* pData, long long nCount) = 0;   // 0x50
};

struct sub_0000000140326C60_Base
{
    void* pVtable;                              // 0x00
    sub_0000000140326C60_Buffer* pBuffer;       // 0x08
    int nState;                                 // 0x10
};

struct sub_0000000140326C60_Stream
{
    int* pVbTable;                              // 0x00

    sub_0000000140326C60_Base* Base()
    {
        return reinterpret_cast<sub_0000000140326C60_Base*>(reinterpret_cast<char*>(this) + pVbTable[1]);
    }
};

int sub_00000001400E7CB0(void* pFirst, void* pSecond, const char* szFormat, ...);   // 0x00000001400E7CB0

inline sub_0000000140326C60_Stream* Write_141327A70(sub_0000000140326C60_Stream* pThis, const char* pData, long long nCount)
{
    if (nCount > 0)
    {
        int nState = pThis->Base()->nState;
        if (!nState)
        {
            if (pThis->Base()->pBuffer->Write(pData, nCount) != nCount)
                pThis->Base()->nState |= 1;
        }
        else
        {
            pThis->Base()->nState = nState | 1;
        }
    }
    return pThis;
}

// Writes a byte as an unsigned decimal number.
// 0x0000000141327A70
sub_0000000140326C60_Stream* sub_0000000141327A70(sub_0000000140326C60_Stream* pThis, unsigned char nValue)
{
    char aText[0x18];
    long long nCount = sub_00000001400E7CB0(aText, (void*)sizeof(aText), "%u", nValue);
    return Write_141327A70(pThis, aText, nCount);
}
