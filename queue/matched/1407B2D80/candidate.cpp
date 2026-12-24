struct Callable_1407B2D80
{
    virtual void Slot0();
    virtual void Invoke(int* pValue);
};

struct Delegate_1407B2D80
{
    unsigned long long nBits;

    Callable_1407B2D80* Get()
    {
        if (*(unsigned char*)this & 1)
            return (Callable_1407B2D80*)(nBits & ~1ull);
        return (Callable_1407B2D80*)this;
    }

    void Call(int nValue)
    {
        Get()->Invoke(&nValue);
    }
};

struct Owner_1407B2D80
{
    unsigned char aUnknown00[0x30];
    int nValue;
    unsigned char aUnknown34[0x14];
    void* pSource;
    unsigned char aUnknown50[0x78];
    Delegate_1407B2D80 tDelegate;
};

// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) void sub_000000014075BE60(void* pSource, int* pValue);   // 0x000000014075BE60

// 0x00000001407B2D80
void sub_00000001407B2D80(Owner_1407B2D80* pOwner)
{
    int nValue = pOwner->nValue;
    sub_000000014075BE60(pOwner->pSource, &nValue);
    pOwner->tDelegate.Call(nValue);
}
