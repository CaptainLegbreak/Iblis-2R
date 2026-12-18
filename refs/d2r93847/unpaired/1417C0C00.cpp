struct sub_00000001417C0C00_Object
{
    virtual void Virtual0();
    virtual void Virtual1();
    virtual void Virtual2();
    virtual void Virtual3();
    virtual void Virtual4();
    virtual void Virtual5();
    virtual void Virtual6();
};

extern sub_00000001417C0C00_Object* g_0000000143BF6C38;   // 0x0000000143BF6C38

// 0x00000001417C0C00
bool sub_00000001417C0C00()
{
    if (g_0000000143BF6C38)
    {
        g_0000000143BF6C38->Virtual6();
        return true;
    }

    return false;
}
