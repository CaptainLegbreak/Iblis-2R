class Target_00000001410889B0
{
public:
    virtual void Slot0();
    virtual void Apply(const void* pValue);   // vtable slot 1
};

struct Tagged_00000001410889B0
{
    unsigned long long nValue;

    Target_00000001410889B0* Get()
    {
        if (*(const unsigned char*)this & 1)
        {
            return (Target_00000001410889B0*)(nValue & ~1ULL);
        }
        return (Target_00000001410889B0*)this;
    }
};

struct Message_00000001410889B0 { char pad0[0x38]; Tagged_00000001410889B0 tTarget; };

// 0x00000001410889B0
void sub_00000001410889B0(Message_00000001410889B0* pMessage, const int* pValue)
{
    if (*pValue != 0)
    {
        pMessage->tTarget.Get()->Apply(pValue);
        return;
    }
    pMessage->tTarget.Get()->Apply("");
}
