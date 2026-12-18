// Passes the message to the fifth virtual function of the UI message pool.

struct D2UIMessagePoolStrc
{
    virtual void Virtual0();
    virtual void Virtual1();
    virtual void Virtual2();
    virtual void Virtual3();
    virtual void Virtual4(void* pMessage);
};

D2UIMessagePoolStrc* sub_0000000140846010();   // 0x0000000140846010

// 0x000000014090AB70
void sub_000000014090AB70(void* pUnused, void* pMessage)
{
    D2UIMessagePoolStrc* pPool = sub_0000000140846010();
    pPool->Virtual4(pMessage);
}
