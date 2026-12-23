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

void sub_00000001413425F0(void* pObject);   // 0x00000001413425F0

struct Owner
{
    void* pVtable;
    void* pObject;
};

// 0x000000014131B880
void sub_000000014131B880(Owner* pOwner, Holder* pHolder)
{
    sub_00000001413425F0(pOwner->pObject);
    bool bValue = true;
    pHolder->Get()->Set(&bValue);
}
