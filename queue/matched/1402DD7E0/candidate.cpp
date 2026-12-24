extern "C" unsigned long long __cdecl strlen(const char* sz);
#pragma intrinsic(strlen)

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

sub_00000001402DD770_Stream* sub_00000001402DD770(sub_00000001402DD770_Stream* pThis, const char* pData, long long nCount);   // 0x00000001402DD770

// The body of 0x1402DD770, which link-time code generation inlined for the constant "(null)" write.
inline sub_00000001402DD770_Stream* WriteInline(sub_00000001402DD770_Stream* pThis, const char* pData, long long nCount)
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

// 0x00000001402DD7E0
sub_00000001402DD770_Stream* sub_00000001402DD7E0(sub_00000001402DD770_Stream* pThis, const char* pString)
{
    if (pString)
        return sub_00000001402DD770(pThis, pString, StringLength(pString));
    return WriteInline(pThis, "(null)", 6);
}
