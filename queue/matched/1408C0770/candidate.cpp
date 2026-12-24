struct sub_00000001408C0770Res
{
    void* p0;
    void* p8;

    sub_00000001408C0770Res() {}
};

sub_00000001408C0770Res D2HandleStrc(void* p1, void* p2);   // 0x0000000140E8B8A0

struct sub_00000001408C0770Strc
{
    sub_00000001408C0770Res Get(void* p1, void* p2);
};

// 0x00000001408C0770
sub_00000001408C0770Res sub_00000001408C0770Strc::Get(void* p1, void* p2)
{
    return D2HandleStrc(p1, p2);
}
