struct Callable_140C79180
{
    virtual void Slot0();
    virtual void Invoke(void** ppArg);
};

struct Delegate_140C79180
{
    unsigned long long nBits;

    Callable_140C79180* Get()
    {
        if (*(unsigned char*)this & 1)
            return (Callable_140C79180*)(nBits & ~1ull);
        return (Callable_140C79180*)this;
    }
};

struct Owner_140C79180
{
    unsigned char aUnknown00[0x150];
    Delegate_140C79180 tDelegate;
};

// 0x0000000140C79180
void sub_0000000140C79180(Owner_140C79180* pOwner, void* pArg)
{
    if (pOwner->tDelegate.Get())
    {
        void* pCopy = pArg;
        pOwner->tDelegate.Get()->Invoke(&pCopy);
    }
}
