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

struct Service_1413425F0
{
    void sub_00000001413425F0();   // 0x00000001413425F0
};

struct Owner
{
    void* pVtable;
    void* pObject;
};

// 0x000000014131B880
void sub_000000014131B880(Owner* pOwner, Holder* pHolder)
{
    ((Service_1413425F0*)(pOwner->pObject))->sub_00000001413425F0();
    bool bValue = true;
    pHolder->Get()->Set(&bValue);
}
