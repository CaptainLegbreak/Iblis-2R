// Calls virtual +0x70 of the object 0x140642330 returns, with true (tail call).

struct sub_0000000140642330_Object
{
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual void vf40();
    virtual void vf48();
    virtual void vf50();
    virtual void vf58();
    virtual void vf60();
    virtual void vf68();
    virtual void vf70(bool bValue);
};

sub_0000000140642330_Object* sub_0000000140642330();   // 0x0000000140642330

// 0x000000014141CDC0
void sub_000000014141CDC0()
{
    sub_0000000140642330()->vf70(true);
}
