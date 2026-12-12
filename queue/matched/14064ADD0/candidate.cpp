// Sets a value on the held interface (slot 7) and reports whether reading it back (slot 5) gives the same value.
struct sub_000000014064ADD0_Interface
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual unsigned long long GetValue();
    virtual void Slot6();
    virtual void SetValue(unsigned long long nValue);
};

struct sub_000000014064ADD0_Holder
{
    sub_000000014064ADD0_Interface* pInterface;   // 0x00
};

// 0x000000014064ADD0
bool sub_000000014064ADD0(sub_000000014064ADD0_Holder* pHolder, unsigned int nValue)
{
    sub_000000014064ADD0_Interface* pInterface = pHolder->pInterface;
    pInterface->SetValue(nValue);
    return pInterface->GetValue() == nValue;
}
