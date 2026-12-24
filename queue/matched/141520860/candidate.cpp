struct D2Interface1415AEF60Strc
{
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04(void* pArg);
};

extern D2Interface1415AEF60Strc* g_0000000141D22DB0;   // 0x0000000141D22DB0
extern void* g_0000000141D22DB8;   // 0x0000000141D22DB8

// 0x0000000141520860
void sub_0000000141520860()
{
    g_0000000141D22DB0->Virtual04(g_0000000141D22DB8);
}
