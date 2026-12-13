struct D2Interface140BBF490Strc
{
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual long Virtual07(void* pArg);
    virtual long Virtual08(void* pArg);
};

struct D2Object140BBF490Strc
{
    char pad0x00[0x10];
    D2Interface140BBF490Strc* pInterface;    // 0x10
};

// 0x0000000140BBF490
long sub_0000000140BBF490(D2Object140BBF490Strc* pObject, void* pArg)
{
    if (pObject->pInterface)
    {
        return pObject->pInterface->Virtual08(pArg);
    }

    return 0x8007000E;
}
