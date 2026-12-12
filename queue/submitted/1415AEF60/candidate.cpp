struct D2Interface1415AEF60Strc
{
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04(void* pArg);
};

extern D2Interface1415AEF60Strc* g_0000000141E11FF0;   // 0x0000000141E11FF0
extern void* g_0000000141E11FF8;   // 0x0000000141E11FF8

// 0x00000001415AEF60
void sub_00000001415AEF60()
{
    g_0000000141E11FF0->Virtual04(g_0000000141E11FF8);
}
