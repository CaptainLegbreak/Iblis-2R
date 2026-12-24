struct Callable_140BFDC40
{
    virtual void Slot0();
    virtual void Invoke(void** ppArg);
};

struct Delegate_140BFDC40
{
    unsigned long long nBits;

    Callable_140BFDC40* Get()
    {
        if (*(unsigned char*)this & 1)
            return (Callable_140BFDC40*)(nBits & ~1ull);
        return (Callable_140BFDC40*)this;
    }
};

struct Owner_140BFDC40
{
    unsigned char aUnknown00[0x178];
    Delegate_140BFDC40 tDelegate;
};

// 0x0000000140BFDC40
void sub_0000000140BFDC40(Owner_140BFDC40* pOwner, void* pArg)
{
    if (pOwner->tDelegate.Get())
    {
        void* pCopy = pArg;
        pOwner->tDelegate.Get()->Invoke(&pCopy);
    }
}
