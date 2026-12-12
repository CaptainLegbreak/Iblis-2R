struct Callable_140C791D0
{
    virtual void Slot0();
    virtual void Invoke(void** ppArg);
};

struct Delegate_140C791D0
{
    unsigned long long nBits;

    Callable_140C791D0* Get()
    {
        if (*(unsigned char*)this & 1)
            return (Callable_140C791D0*)(nBits & ~1ull);
        return (Callable_140C791D0*)this;
    }
};

struct Owner_140C791D0
{
    unsigned char aUnknown00[0x178];
    Delegate_140C791D0 tDelegate;
};

// 0x0000000140C791D0
void sub_0000000140C791D0(Owner_140C791D0* pOwner, void* pArg)
{
    if (pOwner->tDelegate.Get())
    {
        void* pCopy = pArg;
        pOwner->tDelegate.Get()->Invoke(&pCopy);
    }
}
