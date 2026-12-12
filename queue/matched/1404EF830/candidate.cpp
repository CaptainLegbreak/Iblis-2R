struct In { char pad[0x20038]; int mode; char pad2[0x403E0 - 0x2003C]; bool flag; };
struct Obj { char pad[0x20320]; In* in; };

// 0x00000001404EF830
void sub_00000001404EF830(Obj* o, bool b)
{
    In* p = o->in;
    if (p->mode == 2 || !b)
        p->flag = b;
}
