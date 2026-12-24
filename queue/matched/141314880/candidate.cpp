class IHandler_141314880
{
public:
    virtual void vfunc0();
    virtual void Invoke(bool* pFlag, short* pValue);
};

struct Holder_141314880
{
    unsigned long long nTagged;     // 0x00

    bool IsTagged() const
    {
        return (nTagged & 1) != 0;
    }

    IHandler_141314880* Get()
    {
        return IsTagged() ? (IHandler_141314880*)(nTagged & ~1ull) : (IHandler_141314880*)this;
    }
};

struct Owner_141314880
{
    char pad_0000[0x40];            // 0x00
    Holder_141314880 handler;       // 0x40
};

// 0x0000000141314880
void sub_0000000141314880(Owner_141314880* pOwner, short nValue)
{
    if (pOwner->handler.Get())
    {
        short nCopy = nValue;
        bool bFlag = true;
        pOwner->handler.Get()->Invoke(&bFlag, &nCopy);
    }
}
