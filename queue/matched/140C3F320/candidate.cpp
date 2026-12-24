void sub_000000014005CC40(void* p); // 0x000000014005CC40
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Obj_140C3F320 { char a[0x18]; char b[0x18]; };

// 0x0000000140C3F320
void sub_0000000140C3F320(Obj_140C3F320* p)
{
    sub_000000014005CC40(p->b);
    sub_000000014005CC40(p->a);
}
