struct D2Interface140ADFAE0Strc
{
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual int Virtual07();
};

struct D2Object140ADFAE0Strc
{
    char pad0x00[0x48];
    D2Interface140ADFAE0Strc* pInterface;   // 0x48
};

// 0x0000000140ADFAE0
long long sub_0000000140ADFAE0(D2Object140ADFAE0Strc* pObject)
{
    return pObject->pInterface->Virtual07();
}
