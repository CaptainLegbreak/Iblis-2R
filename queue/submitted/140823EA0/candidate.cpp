struct Callable_140823EA0
{
    virtual void Slot0();
    virtual void Invoke(int* pValue);
};

struct Delegate_140823EA0
{
    unsigned long long nBits;

    Callable_140823EA0* Get()
    {
        if (*(unsigned char*)this & 1)
            return (Callable_140823EA0*)(nBits & ~1ull);
        return (Callable_140823EA0*)this;
    }

    void Call(int nValue)
    {
        Get()->Invoke(&nValue);
    }
};

struct Owner_140823EA0
{
    unsigned char aUnknown00[0x30];
    int nValue;
    unsigned char aUnknown34[0x14];
    void* pSource;
    unsigned char aUnknown50[0x78];
    Delegate_140823EA0 tDelegate;
};

// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) void sub_00000001407CCD80(void* pSource, int* pValue);   // 0x00000001407CCD80

// 0x0000000140823EA0
void sub_0000000140823EA0(Owner_140823EA0* pOwner)
{
    int nValue = pOwner->nValue;
    sub_00000001407CCD80(pOwner->pSource, &nValue);
    pOwner->tDelegate.Call(nValue);
}
