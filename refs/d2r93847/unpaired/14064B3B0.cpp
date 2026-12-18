// Calls the third virtual (+0x10) of the object 0x14063F2F0 returns, then runs 0x140640470 (tail call).

struct sub_000000014063F2F0_Object
{
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
};

sub_000000014063F2F0_Object* sub_000000014063F2F0();   // 0x000000014063F2F0
void sub_0000000140640470();   // 0x0000000140640470

// 0x000000014064B3B0
void sub_000000014064B3B0()
{
    sub_000000014063F2F0()->vf10();
    sub_0000000140640470();
}
