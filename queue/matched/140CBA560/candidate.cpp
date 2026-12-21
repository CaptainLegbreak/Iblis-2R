void sub_000000014005CC30(void* p); // 0x000000014005CC30
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Obj_140CBA560 { char a[0x18]; char b[0x18]; };

// 0x0000000140CBA560
void sub_0000000140CBA560(Obj_140CBA560* p)
{
    sub_000000014005CC30(p->b);
    sub_000000014005CC30(p->a);
}
