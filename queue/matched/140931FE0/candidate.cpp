struct sub_0000000140931FE0Res
{
    void* p0;
    void* p8;

    sub_0000000140931FE0Res() {}
};

sub_0000000140931FE0Res D2HandleStrc(void* p1, void* p2);   // 0x0000000140F0FBD0

struct sub_0000000140931FE0Strc
{
    sub_0000000140931FE0Res Get(void* p1, void* p2);
};

// 0x0000000140931FE0
sub_0000000140931FE0Res sub_0000000140931FE0Strc::Get(void* p1, void* p2)
{
    return D2HandleStrc(p1, p2);
}
