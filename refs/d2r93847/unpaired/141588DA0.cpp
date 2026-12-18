// FMOD (fmod4) API wrapper: validates the handle (0x14159A050) and forwards to the implementation's twelfth
// virtual function.

struct sub_0000000141588DA0_Impl
{
    virtual void Virtual0();
    virtual void Virtual1();
    virtual void Virtual2();
    virtual void Virtual3();
    virtual void Virtual4();
    virtual void Virtual5();
    virtual void Virtual6();
    virtual void Virtual7();
    virtual void Virtual8();
    virtual void Virtual9();
    virtual void Virtual10();
    virtual int Virtual11();
};

int sub_000000014159A050(void* hHandle, sub_0000000141588DA0_Impl** ppImpl);   // 0x000000014159A050

// 0x0000000141588DA0
int sub_0000000141588DA0(void* hHandle)
{
    sub_0000000141588DA0_Impl* pImpl;
    int nResult = sub_000000014159A050(hHandle, &pImpl);
    if (nResult != 0)
    {
        return nResult;
    }

    return pImpl->Virtual11();
}
