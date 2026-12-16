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

extern "C" unsigned long long strlen(const char* pString);
#pragma intrinsic(strlen)

sub_0000000140326C60_Stream* sub_0000000140326C60(sub_0000000140326C60_Stream* pThis, const char* pData, long long nCount);   // 0x0000000140326C60

// Writes a C string, or "<<<NULL>>>" for a null pointer (the write inlined for the constant).
// 0x00000001413295D0
sub_0000000140326C60_Stream* sub_00000001413295D0(sub_0000000140326C60_Stream* pThis, const char* pText)
{
    if (!pText)
    {
        int nState = pThis->Base()->nState;
        if (!nState)
        {
            if (pThis->Base()->pBuffer->Write("<<<NULL>>>", 10) != 10)
                pThis->Base()->nState |= 1;
        }
        else
        {
            pThis->Base()->nState = nState | 1;
        }
        return pThis;
    }
    return sub_0000000140326C60(pThis, pText, strlen(pText));
}
