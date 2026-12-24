struct Obj { char pad[0x18]; int nState; };
int sub_0000000140BF3410(Obj* o, void* p, int n);   // 0x0000000140BF3410

// 0x0000000140BF2BD0
void sub_0000000140BF2BD0(Obj* o, void* p)
{
    if (o->nState != 3 && sub_0000000140BF3410(o, p, 2) == 0)
        o->nState = 3;
}
