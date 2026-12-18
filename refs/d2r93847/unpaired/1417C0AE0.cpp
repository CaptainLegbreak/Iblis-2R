// 0x00000001417C0AE0  forwards its four arguments to the global service 0x143BF6C38 (virtual at +0x18); 0 when
// there is no service
// D2R-only (bgs-sdk area).

struct sub_00000001417C0C00_Object
{
    virtual void Virtual0();
    virtual void Virtual1();
    virtual void Virtual2();
    virtual int Virtual3(void* p1, void* p2, void* p3, void* p4);   // +0x18
};

extern sub_00000001417C0C00_Object* g_0000000143BF6C38;   // 0x0000000143BF6C38

// 0x00000001417C0AE0
int sub_00000001417C0AE0(void* p1, void* p2, void* p3, void* p4)
{
    if (g_0000000143BF6C38)
    {
        return g_0000000143BF6C38->Virtual3(p1, p2, p3, p4);
    }
    return 0;
}
