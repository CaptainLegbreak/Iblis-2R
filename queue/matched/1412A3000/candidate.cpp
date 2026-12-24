struct sub_00000001402DD770_Buffer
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

struct sub_00000001402DD770_Base
{
    void* pVtable;                              // 0x00
    sub_00000001402DD770_Buffer* pBuffer;       // 0x08
    int nState;                                 // 0x10
};

struct sub_00000001402DD770_Stream
{
    int* pVbTable;                              // 0x00

    sub_00000001402DD770_Base* Base()
    {
        return reinterpret_cast<sub_00000001402DD770_Base*>(reinterpret_cast<char*>(this) + pVbTable[1]);
    }
};

extern "C" unsigned long long strlen(const char* pString);
#pragma intrinsic(strlen)

sub_00000001402DD770_Stream* sub_00000001402DD770(sub_00000001402DD770_Stream* pThis, const char* pData, long long nCount);   // 0x00000001402DD770

// Writes a C string, or "<<<NULL>>>" for a null pointer (the write inlined for the constant).
// 0x00000001412A3000
sub_00000001402DD770_Stream* sub_00000001412A3000(sub_00000001402DD770_Stream* pThis, const char* pText)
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
    return sub_00000001402DD770(pThis, pText, strlen(pText));
}
