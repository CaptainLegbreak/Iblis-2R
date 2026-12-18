struct sub_000000014108C5C0_Target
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
    virtual void* Virtual9(void* pResult, void* pArg1, void* pArg2, void* pArg3);
};

struct sub_000000014108C5C0_Self
{
    char _unk0x00[0x20];
    sub_000000014108C5C0_Target* pTarget;                // +0x20
};

// 0x000000014108C5C0
void* sub_000000014108C5C0(sub_000000014108C5C0_Self* pSelf, void* pResult, void* pArg1, void* pArg2, void* pArg3)
{
    pSelf->pTarget->Virtual9(pResult, pArg1, pArg2, pArg3);
    return pResult;
}
