extern "C" unsigned long long __cdecl strlen(const char* sz);
#pragma intrinsic(strlen)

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

sub_0000000140326C60_Stream* sub_0000000140326C60(sub_0000000140326C60_Stream* pThis, const char* pData, long long nCount);   // 0x0000000140326C60

// The body of 0x140326C60, which link-time code generation inlined for the constant "(null)" write.
inline sub_0000000140326C60_Stream* WriteInline(sub_0000000140326C60_Stream* pThis, const char* pData, long long nCount)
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

inline long long StringLength(const char* pString)
{
    if (*pString)
        return strlen(pString);
    return 0;
}

// 0x0000000140326CD0
sub_0000000140326C60_Stream* sub_0000000140326CD0(sub_0000000140326C60_Stream* pThis, const char* pString)
{
    if (pString)
        return sub_0000000140326C60(pThis, pString, StringLength(pString));
    return WriteInline(pThis, "(null)", 6);
}
