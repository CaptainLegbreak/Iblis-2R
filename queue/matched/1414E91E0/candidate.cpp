struct D2Target1414E91E0Strc
{
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
};

struct D2Object1414E91E0Strc
{
    char pad0x00[0xD0];
    D2Target1414E91E0Strc* pTarget;     // 0xD0
};

// 0x00000001414E91E0
void sub_00000001414E91E0(D2Object1414E91E0Strc* pObject)
{
    if (pObject->pTarget)
    {
        pObject->pTarget->Virtual04();
    }
}
