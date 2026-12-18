// Runs the third virtual function of the object at +0x108 of the third argument; returns the second argument.

struct sub_000000014109DBE0_Object
{
    virtual void Virtual0();
    virtual void Virtual1();
    virtual void Virtual2();
};

struct sub_000000014109DBE0_Owner
{
    char _unk0x00[0x108];
    sub_000000014109DBE0_Object* pObject;            // +0x108
};

// 0x000000014109DBE0
void* sub_000000014109DBE0(void* pUnused, void* pResult, sub_000000014109DBE0_Owner* pOwner)
{
    pOwner->pObject->Virtual2();
    return pResult;
}
