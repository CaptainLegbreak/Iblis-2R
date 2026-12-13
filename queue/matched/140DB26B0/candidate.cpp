struct D2Child140DB26B0Strc
{
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void Virtual0A();
    virtual void Virtual0B();
    virtual void Virtual0C();
    virtual void Virtual0D();
    virtual void Virtual0E();
    virtual void Virtual0F();
    virtual void Virtual10();
    virtual void Virtual11();
    virtual void Virtual12();
    virtual int Virtual13();
};

struct D2Object140DB26B0Strc
{
    char pad0x00[0xC0];
    int nChildren;                      // 0xC0
    char pad0xC4[0xC8 - 0xC4];
    D2Child140DB26B0Strc* pChildren[1]; // 0xC8
};

// 0x0000000140DB26B0
int sub_0000000140DB26B0(D2Object140DB26B0Strc* pObject)
{
    int nResult = 0;
    for (int i = 0; i < pObject->nChildren; ++i)
    {
        nResult = pObject->pChildren[i]->Virtual13();
    }
    return nResult;
}
