struct D2Interface1415D45B0Strc
{
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04(void* pArg);
};

extern D2Interface1415D45B0Strc* g_0000000141D6B9B0;   // 0x0000000141D6B9B0
extern void* g_0000000141D6B9B8;   // 0x0000000141D6B9B8

// 0x0000000141545DC0
void sub_0000000141545DC0()
{
    g_0000000141D6B9B0->Virtual04(g_0000000141D6B9B8);
}
