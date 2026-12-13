struct Obj { char pad[0x18]; int nState; };
int sub_0000000140C6E860(Obj* o, void* p, int n);   // 0x0000000140C6E860

// 0x0000000140C6E020
void sub_0000000140C6E020(Obj* o, void* p)
{
    if (o->nState != 3 && sub_0000000140C6E860(o, p, 2) == 0)
        o->nState = 3;
}
