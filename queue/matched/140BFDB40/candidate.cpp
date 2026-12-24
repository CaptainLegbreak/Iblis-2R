struct Callable_140BFDB40
{
    virtual void Slot0();
    virtual void Invoke(void** ppArg);
};

struct Delegate_140BFDB40
{
    unsigned long long nBits;

    Callable_140BFDB40* Get()
    {
        if (*(unsigned char*)this & 1)
            return (Callable_140BFDB40*)(nBits & ~1ull);
        return (Callable_140BFDB40*)this;
    }
};

struct Owner_140BFDB40
{
    unsigned char aUnknown00[0x100];
    Delegate_140BFDB40 tDelegate;
};

// 0x0000000140BFDB40
void sub_0000000140BFDB40(Owner_140BFDB40* pOwner, void* pArg)
{
    if (pOwner->tDelegate.Get())
    {
        void* pCopy = pArg;
        pOwner->tDelegate.Get()->Invoke(&pCopy);
    }
}
