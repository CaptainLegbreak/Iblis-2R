struct ICallable_1410B8F50
{
    virtual void Slot0();
    virtual void Invoke(void* pArg1, void* pArg2);
};

struct CallableSlot_1410B8F50
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long nValue;
    };
    char aPadding[0x28 - 0x08];

    ICallable_1410B8F50* Get()
    {
        return bHeap ? (ICallable_1410B8F50*)(nValue & ~1ull) : (ICallable_1410B8F50*)this;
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

struct Owner_1410B8F50
{
    char aPad[0xA8];
    CallableSlot_1410B8F50* pSlots;
    unsigned long long nCount;
};

// 0x00000001410B8F50
void sub_00000001410B8F50(Owner_1410B8F50* pThis, void* pArg1, void* pArg2)
{
    for (unsigned long long i = 0; i < pThis->nCount; ++i)
    {
        if (pThis->pSlots[i])
            pThis->pSlots[i](pArg1, pArg2);
    }
}
