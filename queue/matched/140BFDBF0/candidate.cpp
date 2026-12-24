struct Callable_140BFDBF0
{
    virtual void Slot0();
    virtual void Invoke(void** ppArg);
};

struct Delegate_140BFDBF0
{
    unsigned long long nBits;

    Callable_140BFDBF0* Get()
    {
        if (*(unsigned char*)this & 1)
            return (Callable_140BFDBF0*)(nBits & ~1ull);
        return (Callable_140BFDBF0*)this;
    }
};

struct Owner_140BFDBF0
{
    unsigned char aUnknown00[0x150];
    Delegate_140BFDBF0 tDelegate;
};

// 0x0000000140BFDBF0
void sub_0000000140BFDBF0(Owner_140BFDBF0* pOwner, void* pArg)
{
    if (pOwner->tDelegate.Get())
    {
        void* pCopy = pArg;
        pOwner->tDelegate.Get()->Invoke(&pCopy);
    }
}
