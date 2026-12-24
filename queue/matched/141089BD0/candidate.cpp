class Target_0000000141089BD0
{
public:
    virtual void Slot0();
    virtual void Apply(const void* pValue);   // vtable slot 1
};

struct Tagged_0000000141089BD0
{
    unsigned long long nValue;

    Target_0000000141089BD0* Get()
    {
        if (*(const unsigned char*)this & 1)
        {
            return (Target_0000000141089BD0*)(nValue & ~1ULL);
        }
        return (Target_0000000141089BD0*)this;
    }
};

struct Message_0000000141089BD0 { char pad0[0x30]; Tagged_0000000141089BD0 tTarget; };

// 0x0000000141089BD0
void sub_0000000141089BD0(Message_0000000141089BD0* pMessage, const int* pValue)
{
    if (*pValue != 0)
    {
        pMessage->tTarget.Get()->Apply(pValue);
        return;
    }
    pMessage->tTarget.Get()->Apply("");
}
