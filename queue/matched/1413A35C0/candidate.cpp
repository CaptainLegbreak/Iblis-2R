class IHandler_1413A35C0
{
public:
    virtual void vfunc0();
    virtual void Invoke(bool* pFlag, short* pValue);
};

struct Holder_1413A35C0
{
    unsigned long long nTagged;     // 0x00

    bool IsTagged() const
    {
        return (nTagged & 1) != 0;
    }

    IHandler_1413A35C0* Get()
    {
        return IsTagged() ? (IHandler_1413A35C0*)(nTagged & ~1ull) : (IHandler_1413A35C0*)this;
    }
};

struct Owner_1413A35C0
{
    char pad_0000[0x40];            // 0x00
    Holder_1413A35C0 handler;       // 0x40
};

// 0x00000001413A35C0
void sub_00000001413A35C0(Owner_1413A35C0* pOwner, short nValue)
{
    if (pOwner->handler.Get())
    {
        short nCopy = nValue;
        bool bFlag = true;
        pOwner->handler.Get()->Invoke(&bFlag, &nCopy);
    }
}
