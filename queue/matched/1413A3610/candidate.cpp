struct ICallable_1413A3610
{
    virtual void Slot0();
    virtual void Invoke(bool&& bValue, short&& nValue);
};

// A function object: the callable lives inline, or on the heap when the low bit of the first word is set.
struct Function_1413A3610
{
    union
    {
        unsigned long long nStorage;        // 0x00
        unsigned char bOnHeap : 1;          // 0x00
    };

    ICallable_1413A3610* Get() { return bOnHeap ? (ICallable_1413A3610*)(nStorage & ~1ull) : (ICallable_1413A3610*)this; }

    explicit operator bool() { return Get() != 0; }

    void operator()(bool bValue, short nValue)
    {
        Get()->Invoke(static_cast<bool&&>(bValue), static_cast<short&&>(nValue));
    }
};

struct Owner_1413A3610
{
    char unk0x00[0x40];
    Function_1413A3610 onEvent;             // 0x40
};

// 0x00000001413A3610
void sub_00000001413A3610(Owner_1413A3610* pOwner)
{
    if (pOwner->onEvent)
        pOwner->onEvent(false, 0);
}
