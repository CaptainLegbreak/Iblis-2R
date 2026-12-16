struct ICallable_14113D590
{
    virtual void Slot0();
    virtual void Invoke(void* pArg1, void* pArg2);
};

struct CallableSlot_14113D590
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long nValue;
    };
    char aPadding[0x28 - 0x08];

    ICallable_14113D590* Get()
    {
        return bHeap ? (ICallable_14113D590*)(nValue & ~1ull) : (ICallable_14113D590*)this;
    }

    explicit operator bool()
    {
        return Get() != 0;
    }

    void operator()(void* pArg1, void* pArg2)
    {
        Get()->Invoke(pArg1, pArg2);
    }
};

struct Owner_14113D590
{
    char aPad[0xA8];
    CallableSlot_14113D590* pSlots;
    unsigned long long nCount;
};

// 0x000000014113D590
void sub_000000014113D590(Owner_14113D590* pThis, void* pArg1, void* pArg2)
{
    for (unsigned long long i = 0; i < pThis->nCount; ++i)
    {
        if (pThis->pSlots[i])
            pThis->pSlots[i](pArg1, pArg2);
    }
}
