struct sub_000000014140FBF0_Object
{
    virtual void Virtual0();
    virtual void Virtual1();
    virtual void Virtual2();
    virtual void Virtual3();
    virtual void Virtual4();

    char _unk0x08[0x10];
    int nState;                                      // +0x18
    char _unk0x1C[0xC];
    unsigned long long nTime;                        // +0x28
};

unsigned long long sub_000000014122C2C0();   // 0x000000014122C2C0

// 0x000000014140FBF0
void sub_000000014140FBF0(sub_000000014140FBF0_Object* pObject)
{
    pObject->Virtual4();
    pObject->nTime = sub_000000014122C2C0();
    pObject->nState = 1;
}
