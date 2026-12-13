struct Callable_140C790D0
{
    virtual void Slot0();
    virtual void Invoke(void** ppArg);
};

struct Delegate_140C790D0
{
    unsigned long long nBits;

    Callable_140C790D0* Get()
    {
        if (*(unsigned char*)this & 1)
            return (Callable_140C790D0*)(nBits & ~1ull);
        return (Callable_140C790D0*)this;
    }
};

struct Owner_140C790D0
{
    unsigned char aUnknown00[0x100];
    Delegate_140C790D0 tDelegate;
};

// 0x0000000140C790D0
void sub_0000000140C790D0(Owner_140C790D0* pOwner, void* pArg)
{
    if (pOwner->tDelegate.Get())
    {
        void* pCopy = pArg;
        pOwner->tDelegate.Get()->Invoke(&pCopy);
    }
}
