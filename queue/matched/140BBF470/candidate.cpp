struct D2Interface140BBF470Strc
{
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();

    virtual long Virtual07(void* pArg);
};

struct D2Object140BBF470Strc
{
    char pad0x00[0x10];
    D2Interface140BBF470Strc* pInterface;    // 0x10
};

// 0x0000000140BBF470
long sub_0000000140BBF470(D2Object140BBF470Strc* pObject, void* pArg)
{
    if (pObject->pInterface)
    {
        return pObject->pInterface->Virtual07(pArg);
    }

    return 0x8007000E;
}
