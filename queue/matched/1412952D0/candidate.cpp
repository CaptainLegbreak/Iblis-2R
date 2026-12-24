class Value
{
public:
    virtual void Slot0();
    virtual void Set(const bool* pValue);
};

struct Holder
{
    unsigned long long nStorage;

    Value* Get()
    {
        if (*(unsigned char*)&nStorage & 1)
        {
            return (Value*)(nStorage & ~1ull);
        }
        return (Value*)this;
    }
};

struct Service_1412BBB50
{
    void sub_00000001412BBB50();   // 0x00000001412BBB50
};

struct Owner
{
    void* pVtable;
    void* pObject;
};

// 0x00000001412952D0
void sub_00000001412952D0(Owner* pOwner, Holder* pHolder)
{
    ((Service_1412BBB50*)(pOwner->pObject))->sub_00000001412BBB50();
    bool bValue = true;
    pHolder->Get()->Set(&bValue);
}
