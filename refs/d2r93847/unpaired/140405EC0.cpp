// Game.cpp: runs the call D2RLoader redirected to D2RCore, then the seventh virtual function of 0x140649610's
// object with the value.

struct sub_0000000140405EC0_Object
{
    virtual void Virtual0();
    virtual void Virtual1();
    virtual void Virtual2();
    virtual void Virtual3();
    virtual void Virtual4();
    virtual void Virtual5();
    virtual void Virtual6(int nValue);
};

// D2RLoader redirected this call to D2RCore (0x143E2B4FC); the original callee is unknown, so it has no marker.
void sub_0000000143E2B4FC_Unknown();
sub_0000000140405EC0_Object* sub_0000000140649610();   // 0x0000000140649610

// 0x0000000140405EC0
void sub_0000000140405EC0(int nValue)
{
    sub_0000000143E2B4FC_Unknown();
    sub_0000000140405EC0_Object* pObject = sub_0000000140649610();
    pObject->Virtual6(nValue);
}
