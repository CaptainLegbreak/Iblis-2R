struct D2Interface1415D45B0Strc
{
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04(void* pArg);
};

extern D2Interface1415D45B0Strc* g_0000000141E5AD80;   // 0x0000000141E5AD80
extern void* g_0000000141E5AD88;   // 0x0000000141E5AD88

// 0x00000001415D45B0
void sub_00000001415D45B0()
{
    g_0000000141E5AD80->Virtual04(g_0000000141E5AD88);
}
