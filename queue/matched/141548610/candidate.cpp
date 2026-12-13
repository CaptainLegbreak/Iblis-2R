bool sub_000000014154DB3C(void* p); // 0x000000014154DB3C

struct Obj_141548610 { void* vtbl; char m8[8]; };

// 0x0000000141548610
bool sub_0000000141548610(Obj_141548610* p)
{
    return sub_000000014154DB3C(p->m8) != 0;
}
